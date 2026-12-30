# Yu-Gi-Oh! The Duelists of the Roses - PC build

A way to build and play the USA PlayStation 2 game (SLUS-20515) on a Windows PC from your own disc image.
No game files are included. You need your own copy of the disc.

## Play with RecompLauncher
1. Add the game in RecompLauncher.
2. Select your USA .iso file when asked.
3. Wait for the one-time build (it downloads build tools, so you need an internet connection), then press Play.

## Build without the launcher
Unzip to a folder whose path has no ; % [ or ] in it, open PowerShell there and run:

    .\build.cmd "C:\path\to\your game.iso"

## Controls
Press F1 in the game (or Select + Start on a controller) for the options menu, where keys can be changed.
F5 quick save, F8 quick load, F11 full screen.

## Credits and license
Built on [ps2-native-recomp](https://github.com/exoteric33/ps2-native-recomp) by exoteric33 and contributors,
which started from ps2-web-recomp by Samir Nuri. Graphics code from the PCSX2 Dev Team.

Free software under GPL-3.0-or-later, with no warranty. See LICENSE, NOTICE.txt and LICENSE-MIT.txt.
The original tool's documentation is in README-ps2-native-recomp.md.

## Changes from the original (December 2026)
- host/quickmenu.cpp, host/quickmenu.hpp: new options menu layout and theme
- host/window.cpp: input and data for that menu
- host/keymap.cpp, host/keymap.hpp: one default key per button
- build.cmd, build.ps1, recomplauncher.json: one-step build from a disc image

This is a fan project. It is not affiliated with or endorsed by Konami or the Yu-Gi-Oh! rights holders.
