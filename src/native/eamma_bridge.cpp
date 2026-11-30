// EN-5: the app (eamma.exe) <-> native renderer (game DLL) bridge.
//
// The renderer is compiled into eamma_MMADLLzf_xex.dll, where the game's D3D library lives
// (NATIVE-PLAN.md EN-0); the window, the GPU plugin choice and the run-time latch belong to the app
// in the exe (src/eamma_app.h). The exe loads this DLL early (LoadLibrary, same module the SDK loads
// for the game later) and calls these C exports. g_eamma_native lives here, in the DLL, where every
// hook gate reads it.

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ui/window.h>

#include <atomic>

#include "../eamma_overlay_host.h"
#include "gpu/device.h"
#include "gpu/imgui_overlay_drawer.h"
#include "ufc_native.h"

void SvrInstallCrashTrace(const char* trace_dir);  // crash_trace.cpp

namespace {
// The overlay drawer the app owns (it came from EammaNativeCreateOverlayDrawer); null after shutdown.
std::atomic<bd::gpu::ImGuiOverlayDrawer*> g_overlay{nullptr};
std::atomic<bool> g_capture_pending{false};
}  // namespace

extern "C" {

// The app's OnCreateImmediateDrawer: ImGui overlays (F4 menu, F3 stats) drawn by the plume device at
// Present. The app owns it (unique_ptr; same CRT, virtual destructor).
__declspec(dllexport) rex::ui::ImmediateDrawer* EammaNativeCreateOverlayDrawer() {
  auto* d = new bd::gpu::ImGuiOverlayDrawer();
  g_overlay.store(d);
  return d;
}

// UFC's overlay hook (src/ufc3_app.h OnPreLaunchModule), with the app's drawer and UI thread behind
// `host`. Present runs on the guest thread and ImGui on the UI thread: the UI thread records the overlay
// in the background and Present replays the latest recording; only the first frame, a resize or a new
// font texture draws directly on the UI thread. null = no overlay (shutdown).
__declspec(dllexport) void EammaNativeSetOverlayHost(EammaOverlayHost* host) {
  if (!host) {
    g_overlay.store(nullptr);
    bd::gpu::Video::SetOverlayDrawHook(nullptr);
    return;
  }
  bd::gpu::Video::SetOverlayDrawHook([host](plume::RenderCommandList* cmd, plume::RenderFramebuffer* fb,
                                            uint32_t w, uint32_t h) {
    auto* drawer = g_overlay.load();
    if (!host->HasDialogs()) {
      if (drawer) drawer->ClearCapture();
      return;
    }
    if (!drawer || drawer->NeedsDirectDraw() || !drawer->ReplayLatest(cmd, fb, w, h)) {
      host->CallInUIThreadSynchronous([host, cmd, fb, w, h] {
        bd::gpu::ReblueUIDrawContext ctx(w, h, cmd, fb);
        host->Draw(ctx);
      });
    }
    if (drawer && !g_capture_pending.exchange(true)) {
      host->CallInUIThread([host, w, h] {
        if (auto* d = g_overlay.load())
          d->Capture(w, h, [host](rex::ui::UIDrawContext& ctx) { host->Draw(ctx); });
        g_capture_pending.store(false);
      });
    }
  });
}

__declspec(dllexport) void EammaNativeEnable(bool on) {
  g_eamma_native = on;
  REXLOG_INFO("native: hooks {} (game DLL)", on ? "on" : "off");
}

__declspec(dllexport) void EammaNativeInstallCrashTrace(const char* dir) { SvrInstallCrashTrace(dir); }

__declspec(dllexport) bool EammaNativeCreateDevice(rex::ui::Window* window) {
  return bd::gpu::Video::CreateHostDevice(window);
}

__declspec(dllexport) void EammaNativeRequestResize() { bd::gpu::Video::RequestResize(); }

}  // extern "C"
