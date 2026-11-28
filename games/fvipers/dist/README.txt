FIGHTING VIPERS RECOMP for Linux / Steam Deck
=============================================

An unofficial fan project: not made, approved or supported by SEGA. Use it at your own risk.
Source: https://github.com/jlcampana/ports.fvipers (MIT), on the Model 2 engine
https://github.com/jlcampana/ports.m2 (from vf2-recomp and MAME).

Fighting Vipers (SEGA AM2, 1995, Model 2B CRX) as a native Linux game: the arcade's program is
recompiled to native code from your ROM as it starts, and the rest of the board (SHARC, 3D, tiles,
sound) runs on our own code or MAME's. No game files are included.

WHAT YOU NEED
- Your own MAME set of Fighting Vipers: fvipers.zip (Revision D).
- An x86-64 Linux (the Steam Deck or any distribution from the last few years) with Vulkan.

INSTALL (Steam Deck or PC)
1. Unpack the download (on the Deck, in Desktop Mode: right-click > Extract here).
2. Open a terminal in the FightingVipers folder and run:
       ./install.sh --rom /path/to/fvipers.zip
   It installs to ~/Games/FightingVipers (on the Deck it asks whether you want it on the SD
   card), adds it to Steam (native, no Proton) with its SteamGridDB cover, logo and background
   and, on a PC, to the applications menu. On a PC with Steam open, it asks you to close Steam
   first; with Steam as a Flatpak (Fedora...) it also lets Steam see the game's folder.
   ./install.sh --help lists the options.
3. On the Deck, go back to Game Mode and launch it from your Library.

Without installing: put fvipers.zip in roms/ and run ./FightingVipers.sh.

CONTROLS (gamepad)
  D-pad / stick   move              X  guard    A  punch      B  kick
  Y   guard + punch               RB punch + kick             LB guard + kick
  RT  guard + punch + kick        Start  start
  View (Select)   the menu: display, sound, game, arcade settings, controls, extras and quit
Keyboard: arrows, Z guard, X punch, C kick, 1 start, Esc the menu.
Everything can be changed in the menu (Controls).

THE MENU
  Display: widescreen (16:9, 16:10, 21:9) widens the 3D; Picture shape > 4:3 is the arcade's.
  Arcade: free play (on by default) and the arcade's own test mode (all its settings).
  Extras: the arcade's hidden fighters (Mahler, B.M. and a hidden Sonic) as fighters of their own,
  after Picky at the player select ("?" places).

Settings, screenshots and log.txt are kept in this folder. LICENSES.txt lists the third-party
software it uses.
