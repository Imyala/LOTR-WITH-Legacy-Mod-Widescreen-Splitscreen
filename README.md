<!--
============================================================
 War in the North - Widescreen Mod
 Author:  Imyala
 Version: 1.9.4
 Home:    https://github.com/Imyala/LOTR-WITN-Legacy-Mod-Widescreen-Splitscreen

 Licensed under MIT. Copyright (c) 2026 Imyala.
 Keep this header intact in forks and redistributions.
============================================================
-->

# War in the North - Widescreen Mod

Adds ultrawide support and improves local split screen for **The Lord of the Rings: War in the North - Legacy Edition** on Steam.

**Version 1.9.4** by [Imyala](https://github.com/Imyala) supports the launch build, Patch 1 and Patch 2.

[Installation](#installation) · [Local split screen](#local-split-screen) · [Troubleshooting](#troubleshooting) · [Uninstall](#uninstall) · [Changelog](#changelog)

## Features

- **Ultrawide resolutions** — Adds 2560×1080, 3440×1440, 3840×1600 and 5120×1440 to the video options.
- **HUD and menus** — Keeps both in proportion and positions the HUD at the edges of the screen.
- **Wider camera** — Shows more of the scene on either side without zooming in.
- **Loading screens** — Fills the entire display.
- **Local split screen** — Gives each player a correctly proportioned HUD and a wider camera. Each controller stays assigned to its player.

## Installation

1. Install [Python 3](https://www.python.org/downloads/). Select **Add python.exe to PATH** in the installer.
2. Extract **every file** from the mod ZIP into the game folder containing `witn.exe`. The folder is usually at `...\steamapps\common\LORWIN`.
3. Quit the game completely, then run `install.bat`.
4. Press **Enter** to accept your monitor’s resolution, or type a different resolution and press **Enter**.
5. Launch the game and select that resolution in the video options.

> [!IMPORTANT]
> Run `install.bat` again after each game update.

On a **16:9 monitor**, you can still install the mod for split screen. The standard HUD stays unchanged.

## Local split screen

You need **two controllers**. The game treats a keyboard and one controller as a single player and supports a maximum of two local players.

### Set up your controllers

- Keep **Steam Input** enabled for the game. PlayStation and Switch Pro controllers require it.
- If your Logitech controller has an **X/D** switch on the back, set it to **X**.

### Join a game

1. Connect both controllers before launching the game.
2. As Player 1, enter the hero selection (Fellowship) lobby.
3. Press **Start** on the second controller to join as Player 2.

## Troubleshooting

| Problem | What to do |
| --- | --- |
| `witn.exe is not in this folder` | Extract all mod files into the folder containing `witn.exe`. |
| Python not found | Reinstall Python 3 and select **Add python.exe to PATH**. |
| Permission error | Quit the game completely, then run the installer again. |
| The mod stopped working after a game update | Run `install.bat` again. |

For any other problem, [open a GitHub issue](https://github.com/Imyala/LOTR-WITN-Legacy-Mod-Widescreen-Splitscreen/issues) and paste the **full output from the installer window** into the report.

## Uninstall

Choose either method.

### Command line

Open a terminal in the game folder and run both commands.

```powershell
python witn_patch.py --revert
python witn_hud_shift.py --revert
```

### Steam

Right-click the game in your Steam library, then select **Properties → Installed Files → Verify integrity of game files**.

## Changelog

| Version | Changes |
| --- | --- |
| **1.9.4** | Fixed controllers swapping players in split screen. |
| **1.9.3** | Corrected the overly wide split-screen HUD and widened the camera view. |
| **1.9.2** | Fixed the split-screen camera on ultrawide monitors. |
| **1.9.1** | Added support for resolution entries such as `5120 x 1440` and improved installer error messages. |
| **1.9** | Added support for game Patch 2. |

## Source

[`padpin.c`](padpin.c) contains the source code for the controller routine built into [`witn_patch.py`](witn_patch.py).

## Licence and credits

Copyright © 2026 Imyala. Released under the [MIT Licence](LICENSE).

You’re welcome to fork the mod, improve it or include it in a mod pack. Keep the header intact, credit **Imyala** and link back to the original mod or its [GitHub repository](https://github.com/Imyala/LOTR-WITN-Legacy-Mod-Widescreen-Splitscreen). If you release a modified version, describe what you changed.
