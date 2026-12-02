DEAD OR ALIVE RECOMP for Linux / Steam Deck
==========================================

An unofficial fan project: not made, approved or supported by Tecmo or SEGA. Use it at your own risk.
Source: https://github.com/jlcampana/ports.m2 (games/doa, MIT), on its Model 2 engine (from
vf2-recomp and MAME).

Dead or Alive (Tecmo, 1996, SEGA Model 2B CRX) as a native Linux game: the arcade's program is
recompiled to native code from your ROM as it starts, and the rest of the board (SHARC, 3D, tiles,
sound, the 317-0229 protection) runs on our own code or MAME's. No game files are included.

WHAT YOU NEED
- Your own MAME set of Dead or Alive: doa.zip (Model 2B, Revision C), or any other of MAME's
  versions: doab.zip (Model 2B, Revision B), doaa.zip, doaab.zip or doaae.zip (Model 2A). With more
  than one beside each other in roms/ (or one merged doa.zip), Menu > Arcade settings > Version
  chooses which plays.
- An x86-64 Linux (the Steam Deck or any distribution from the last few years) with Vulkan.

INSTALL (Steam Deck or PC)
1. Unpack the download (on the Deck, in Desktop Mode: right-click > Extract here).
2. Open a terminal in the DeadOrAlive folder and run:
       ./install.sh --rom /path/to/doa.zip
   It installs to ~/Games/DeadOrAlive (on the Deck it asks whether you want it on the SD
   card), adds it to Steam (native, no Proton) with its SteamGridDB cover, logo and background
   and, on a PC, to the applications menu. On a PC with Steam open, it asks you to close Steam
   first; with Steam as a Flatpak (Fedora...) it also lets Steam see the game's folder.
   ./install.sh --help lists the options.
3. On the Deck, go back to Game Mode and launch it from your Library.

Without installing: put doa.zip in roms/ and run ./DeadOrAlive.sh.

CONTROLS (gamepad)
  D-pad / stick   move              X  punch      Y  kick       A  hold
  B   punch + hold                RB punch + kick             RT kick + hold
  LB  punch + kick + hold         Start  start
  View (Select)   the menu: display, sound, game, arcade settings, controls, extras and quit
Keyboard: arrows, Z hold, X punch, C kick, 1 start, Esc the menu.
Everything can be changed in the menu (Controls).

THE MENU
  Display: widescreen (16:9, 16:10, 21:9) widens the 3D; Picture shape > 4:3 is the arcade's.
  Arcade: free play (on by default) and the arcade's own test mode (all its settings).
  Extras: Raidou, the final boss, as a fighter of his own (the game's own place for him, right of
  Gen Fu); the region (Japan, USA, Export: the language of the game's texts; Japan by default).

Settings, screenshots and log.txt are kept in this folder. LICENSES.txt lists the third-party
software it uses.
