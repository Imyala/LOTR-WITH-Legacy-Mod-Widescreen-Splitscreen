============================================================
 War in the North - Widescreen Mod
 Author:  Imyala
 Version: 1.9.4
 Home:    https://github.com/Imyala/LOTR-WITN-Legacy-Mod-Widescreen-Splitscreen
 Licensed under MIT. Copyright (c) 2026 Imyala.
 Keep this header intact in forks and redistributions.
============================================================

For The Lord of the Rings: War in the North - Legacy Edition on Steam.
Works on the launch build, Patch 1 and Patch 2.


WHAT IT DOES
  * Adds ultrawide resolutions to the video options: 2560x1080, 3440x1440,
    3840x1600, 5120x1440.
  * HUD and menus keep their proper shape instead of being stretched, and
    the HUD sits at the edges of the screen.
  * The camera shows more at the sides instead of zooming in.
  * Loading screens fill the screen.
  * Local split screen (two controllers): each half gets a properly shaped
    HUD and a wider camera, and each controller stays with its player.


INSTALL
  1. Install Python 3 from https://www.python.org/downloads/ and tick
     "Add python.exe to PATH" in the installer.
  2. Extract EVERY file from this zip into the game folder, the one that
     contains witn.exe:   ...\steamapps\common\LORWIN
  3. Fully quit the game, run install.bat and press Enter to accept your
     monitor's resolution (or type another one).
  4. Start the game and pick that resolution in the video options.

  After a game update, run install.bat again.
  On a normal 16:9 monitor the mod still installs (for split screen); the
  HUD is left exactly as the game ships it.


UNINSTALL
  In the game folder:   python witn_patch.py --revert
                        python witn_hud_shift.py --revert
  or in Steam: the game > Properties > Installed Files > Verify integrity.


LOCAL SPLIT SCREEN
  * You need two controllers.  Keyboard + one controller is one player, and
    three local players is not possible in this game.
  * Plug both controllers in before launching.  Go to the hero (Fellowship)
    lobby with player 1, then press Start on the second controller.
  * Do not disable Steam Input for the game.  PlayStation and Switch Pro
    controllers only work through it, and a Logitech pad with an X / D
    switch on the back must be set to X.
  * With two local players you cannot join someone else's online game.


KEYS
  F5 / F6        quicksave (F5 out in the levels, F6 in the hub towns)
  Numpad - + *   camera zoom out / in / back to normal


IF SOMETHING GOES WRONG
  * "witn.exe is not in this folder"   the files are not in the game folder.
  * Python not found                   reinstall Python with "Add to PATH".
  * Permission error                   the game is still running - quit it.
  * The mod is gone after an update    run install.bat again.
  * Anything else: open an issue on the GitHub page above and paste the
    whole install window into it.


WHAT'S NEW
  1.9.4   Split screen: the two controllers no longer swap players.
  1.9.3   Split screen: HUD no longer drawn too wide; wider camera.
  1.9.2   Split screen: camera fixed on ultrawide monitors.
  1.9.1   Installer understands "5120 x 1440", clearer error messages.
  1.9     Works on game Patch 2.


LICENCE
  MIT - see LICENSE.  Fork it, improve it, ship it in a mod pack, but keep
  Imyala in the credits, link back to the original and/or the GitHub page
  above, and if you release a modified version say what you changed.
  padpin.c is the source of the controller routine built into witn_patch.py.
