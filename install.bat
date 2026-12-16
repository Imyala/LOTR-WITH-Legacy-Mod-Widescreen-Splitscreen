@echo off
rem ============================================================
rem  War in the North - Widescreen Mod
rem  Author:  Imyala
rem  Version: 1.9.1
rem  Guide:   https://steamcommunity.com/sharedfiles/filedetails/?id=3786147705
rem  Licensed under MIT. Copyright (c) 2026 Imyala.
rem  Keep this header intact in forks and redistributions.
rem ============================================================
cd /d "%~dp0"
title War in the North - Widescreen Mod 1.9.1

echo.
echo   War in the North - Widescreen Mod 1.9.1 - by Imyala
echo   widescreen + HUD, local split screen, F5/F6 save keys, FOV keys

if not exist witn.exe goto nogame
if not exist witn_patch.py goto nofiles
if not exist witn_hud_shift.py goto nofiles

rem --- find a Python 3 that actually runs.  "where python" is not enough: on
rem     a fresh Windows it finds the Microsoft Store placeholder, which is not
rem     Python at all.  Each candidate is asked to start and say it is 3.x.
set PY=
py -3 -c "import sys; sys.exit(0 if sys.version_info[0] == 3 else 1)" >nul 2>&1
if not errorlevel 1 set PY=py -3
if defined PY goto havepython
python -c "import sys; sys.exit(0 if sys.version_info[0] == 3 else 1)" >nul 2>&1
if not errorlevel 1 set PY=python
if defined PY goto havepython
python3 -c "import sys; sys.exit(0 if sys.version_info[0] == 3 else 1)" >nul 2>&1
if not errorlevel 1 set PY=python3
if defined PY goto havepython
goto nopython
:havepython

rem --- everything else is done by the patcher itself: it looks at the monitor,
rem     asks for the resolution, patches witn.exe and repositions the HUD.
%PY% witn_patch.py --setup
if errorlevel 1 goto failed

echo.
pause
exit /b 0

:nogame
echo.
echo   witn.exe is not in this folder.
echo   Copy every file from this package into your game folder, the one
echo   that contains witn.exe, then run install.bat from there:
echo       ...\steamapps\common\LORWIN
echo   If you double-clicked install.bat inside the zip: extract the zip first.
echo.
pause
exit /b 1

:nofiles
echo.
echo   Some of the mod's files are missing from this folder.
echo   Copy EVERY file from the package into the game folder, the one that
echo   contains witn.exe - install.bat on its own is not enough.
echo.
pause
exit /b 1

:nopython
echo.
echo   Python 3 was not found, or the "python" on this PC is only the
echo   Microsoft Store placeholder.
echo   Install it from https://www.python.org/downloads/ and tick
echo   "Add python.exe to PATH" on the first page of the installer,
echo   then close this window and run this again.
echo.
pause
exit /b 1

:failed
echo.
echo   Something went wrong - the message above says what.  Nothing was left
echo   half-applied: both scripts always rebuild from their .original backup.
echo   If you ask for help, copy this whole window - the first lines say
echo   which version of the mod and which game build this is.
echo.
pause
exit /b 1
