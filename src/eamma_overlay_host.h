// eamma - the exe's side of the in-game overlay (F4 settings menu, SDK overlays) for the native renderer.
//
// UFC draws its ImGui overlays from the exe, where its renderer lives. EA MMA's renderer is in the game DLL
// (src/native/eamma_bridge.cpp), while the ImGui drawer, the UI thread and the menus belong to the app in the
// exe (src/eamma_app.h). The exe hands the DLL this interface; the DLL's Present hook calls it to draw.
// Header only, included by both modules (same compiler and CRT, so std::function is fine across them).
#pragma once

#include <functional>

namespace rex::ui {
class UIDrawContext;
}

struct EammaOverlayHost {
  // Any ImGui dialog open (the F4 menu, the SDK's F3 stats...): nothing to draw otherwise.
  virtual bool HasDialogs() = 0;
  // ImGuiDrawer::Draw into ctx (a bd::gpu::ReblueUIDrawContext made by the DLL). UI thread only.
  virtual void Draw(rex::ui::UIDrawContext& ctx) = 0;
  virtual void CallInUIThreadSynchronous(std::function<void()> fn) = 0;
  virtual void CallInUIThread(std::function<void()> fn) = 0;

 protected:
  ~EammaOverlayHost() = default;
};
