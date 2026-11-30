using System.Text.RegularExpressions;

namespace EAMMALauncher;

/// <summary>
/// Fills in the eamma.toml settings a release needs and the zip doesn't ship (since v0.2.0 the zip has no eamma.toml, so
/// unzipping a new release over an old folder never resets anyone's settings). Only missing keys are added:
/// - eamma_native_scale = 2.0, only when there is no eamma.toml at all (a new install).
/// - mods_root = "mods": without it the SDK looks in ..\mods, the folder ABOVE the game's (runtime.cpp SetupVfs).
/// - user_data_root: without it the SDK keeps saves in the game files (user data root = game data root), which is where
///   native-test1 put them. If saves are already there (a profile folder of 16 hex digits, or achievements\), keep using
///   that folder; otherwise "userdata".
/// Relative paths resolve against the working folder, which the launcher sets to its own (NativeRenderer.Launch).
/// </summary>
public static class Defaults
{
    static readonly Regex ProfileDir = new(@"^[0-9A-Fa-f]{16}$");

    public static void Ensure()
    {
        try
        {
            bool fresh = !File.Exists(Paths.Toml);
            var t = new Toml();
            bool changed = false;
            if (fresh)
            {
                t.Set("eamma_native_scale", "2.0");
                changed = true;
            }
            if (t.Get("mods_root") == null)
            {
                t.SetStr("mods_root", "mods");
                changed = true;
            }
            if (t.Get("user_data_root") == null)
            {
                t.SetStr("user_data_root", SavesInGameFiles() ? Path.GetRelativePath(Paths.Root, Paths.Assets) : "userdata");
                changed = true;
            }
            if (changed) t.Save();
            Directory.CreateDirectory(Paths.Mods);
            Directory.CreateDirectory(Paths.UserData);
        }
        catch { /* a read-only folder: the game still runs with its own defaults */ }
    }

    static bool SavesInGameFiles()
    {
        var a = Paths.Assets;
        if (!Directory.Exists(a)) return false;
        return Directory.Exists(Path.Combine(a, "achievements")) ||
               Directory.EnumerateDirectories(a).Any(d => ProfileDir.IsMatch(Path.GetFileName(d)));
    }
}
