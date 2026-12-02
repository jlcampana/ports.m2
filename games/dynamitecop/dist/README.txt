DYNAMITE COP RECOMP for Linux / Steam Deck
==========================================

An unofficial fan project: not made, approved or supported by SEGA. Use it at your own risk.
Source: https://github.com/jlcampana/ports.m2 (games/dynamitecop, MIT), on its Model 2 engine (from
vf2-recomp and MAME).

Dynamite Cop (SEGA, 1998; Dynamite Deka 2 in Japan, SEGA Model 2A CRX) as a native Linux game: the
arcade's program is recompiled to native code from your ROM as it starts, and the rest of the board
(the TGP or SHARC, 3D, tiles, sound, the 315-5881 encryption) runs on our own code or MAME's. No game
files are included. One or two players.

WHAT YOU NEED
- Your own MAME set of Dynamite Cop: dynamcop.zip (Export, Model 2A), or another of MAME's versions:
  dyndeka2.zip (Dynamite Deka 2, Japan, Model 2A), dynamcopb.zip (Export, Model 2B) or
  dyndeka2b.zip (Japan, Model 2B). With more than one beside each other in roms/ (or one merged
  dynamcop.zip), Menu > Arcade settings > Version chooses which plays. The USA Model 2C set
  (dynamcopc) isn't supported.
- An x86-64 Linux (the Steam Deck or any distribution from the last few years) with Vulkan.

INSTALL (Steam Deck or PC)
1. Unpack the download (on the Deck, in Desktop Mode: right-click > Extract here).
2. Open a terminal in the DynamiteCop folder and run:
       ./install.sh --rom /path/to/dynamcop.zip
   It installs to ~/Games/DynamiteCop (on the Deck it asks whether you want it on the SD
   card), adds it to Steam (native, no Proton) with its SteamGridDB cover, logo and background
   and, on a PC, to the applications menu. On a PC with Steam open, it asks you to close Steam
   first; with Steam as a Flatpak (Fedora...) it also lets Steam see the game's folder.
   ./install.sh --help lists the options.
3. On the Deck, go back to Game Mode and launch it from your Library.

Without installing: put dynamcop.zip in roms/ and run ./DynamiteCop.sh.

CONTROLS (gamepad)
  D-pad / stick   move              X  punch      Y  kick       A  jump
  Start  start (free play: no coins needed)
  View (Select)   the menu: display, sound, game, arcade settings, controls and quit
Keyboard: arrows, Z jump, X punch, C kick, 1 start, Esc the menu.
Everything can be changed in the menu (Controls), button combinations too.

THE MENU
  Display: widescreen (16:9, 16:10, 21:9) widens the 3D; Picture shape > 4:3 is the arcade's.
  Arcade: free play (on by default), the version, and the arcade's own test mode (all its settings).

Settings, screenshots and log.txt are kept in this folder. LICENSES.txt lists the third-party
software it uses.
