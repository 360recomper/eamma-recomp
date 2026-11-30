EA Sports MMA Recomp
====================

A native Windows PC port of EA Sports MMA (Xbox 360), made by static
recompilation. It runs the original game's code natively. It is not an emulator.

No game files are included. You need your own copy of the game: a disc image
(.iso) of EA Sports MMA for Xbox 360.


Getting started
---------------
1. Unzip this folder somewhere you can write to (not inside Program Files).
2. Run "EA MMA Launcher.exe".
3. Setup tab: point it at your EA Sports MMA .iso. The launcher copies the game
   files into assets\ and builds the shader cache for your graphics card. This
   takes a few minutes, once.
4. Settings tab: pick the internal resolution (2x = 1440p is the default) and,
   if you have more than one, the graphics card.
5. Play tab: Play.

Needs Windows 10 or 11 (64-bit) and a DirectX 12 graphics card.

In game, F4 (or Back + Start on the controller) opens the settings menu. It
changes the same settings as the launcher's Settings tab.


Coming from the test build (native-test1)
-----------------------------------------
The test build's launcher can't update itself, so do this once: copy
everything inside the zip's EAMMA-Recomp-v... folder into your existing
game folder (the one with assets\ in it) and choose "Replace the files". Your
game files, saves and settings stay as they are, and you don't need to run
Setup again. From now on the launcher updates itself.


Updates
-------
The launcher checks for a new release when it starts (you can turn that off).
An update only replaces the program files. Your settings (eamma.toml), saves
(userdata\), mods\ and game files are never touched, and the replaced files are
kept in update-backups\.


Folders
-------
assets\      the game files from your disc (made by Setup)
userdata\    your saves
mods\        for mods (mod support comes in a later update)
eamma.toml   your settings
logs\        the game's logs (the highest number is the newest)


Known issues
------------
- A rare crash about 15 seconds in when the profile saves.
- Xbox Live features and the Xbox Live Vision camera (Photo Game Face) do not
  work.


Bug reports
-----------
https://github.com/360recomper/eamma-recomp/issues
Please include a screenshot, the newest log from logs\, and the resolution
you play at.


Licence
-------
GPL-3.0 (LICENSE.txt). Third-party credits are in CREDITS.md.
EA Sports MMA is a trademark of Electronic Arts. This project is not affiliated
with or endorsed by Electronic Arts.
