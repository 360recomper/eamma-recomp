// eamma - the in-game settings menu for the native renderer (F4, or Back + Start on the pad), ported
// from UFC's src/native/ufc_settings_menu.h (UFC owner 2026-11-12: "only update the same settings as the
// launcher"; EA MMA owner 2026-11-30: "it should be like our updated UFC F4 menu").
//
// Replaces the SDK's F4 menu under native. It shows only settings that work under native, the same
// eamma.toml keys the launcher's Settings tab writes, each marked "now" (applied live) or "next start".
// Saving edits only the changed key's line in eamma.toml (as the launcher's Toml.cs does) and never calls
// the SDK's cvar::SaveConfig, which rewrites the whole file (UFC: it wrote Windows paths unescaped and the
// game then dropped every setting). The emulated renderer keeps the SDK menu.
#pragma once

struct ImFontAtlas;
namespace rex::ui {
class Window;
}

namespace eamma_settings_menu {

// Native only. Call from EammaApp::OnPostSetup (after the SDK set its F4 bind and pad hook): takes
// over the F4 key, the Back + Start pad combo and the input gate while the menu is open.
void Install(rex::ui::Window* window);

// Bakes Segoe UI (regular + semibold, a ladder of sizes) into the ImGui atlas for the menu, which
// uses the launcher's look. Call from EammaApp::OnConfigureFonts.
void ConfigureFonts(ImFontAtlas* atlas);

}  // namespace eamma_settings_menu
