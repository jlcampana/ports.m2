VIRTUAL-ON RECOMP for Linux / Steam Deck
========================================

An unofficial fan project: not made, approved or supported by SEGA. Use it at your own risk.
Source: https://github.com/jlcampana/ports.m2 (games/virtualon, MIT), from vf2-recomp
(https://github.com/mr-finster/vf2-recomp).

Cyber Troopers Virtual-On (SEGA, 1995, Model 2B CRX) as a native Linux game: the arcade's program
is recompiled to native code from your ROM as it starts, and the rest of the board (SHARC, 3D,
tiles, sound) runs on our own code or MAME's. No game files are included.

You play against the CPU: in the arcade, two players fought on two linked cabinets ("Twin").

WHAT YOU NEED
- Your own MAME set of Virtual-On: von.zip (the Export version; the USA or Japan revision B program
  ROMs work too if they're in the zip).
- An x86-64 Linux (the Steam Deck or any distribution from the last few years) with Vulkan.

INSTALL (Steam Deck or PC)
1. Unpack the download (on the Deck, in Desktop Mode: right-click > Extract here; unpacking it on
   Windows or copying it through a USB stick can lose the files' permissions).
2. Open a terminal in the VirtualOn folder and run:
       ./install.sh --rom /path/to/von.zip
   It installs to ~/Games/VirtualOn (on the Deck it asks whether you want it on the SD card), adds
   it to Steam (native, no Proton) with its SteamGridDB cover, logo and background and, on a PC,
   to the applications menu. On a PC with Steam open, it asks you to close Steam first.
   ./install.sh --help lists the options.
3. On the Deck, go back to Game Mode and launch it from your Library.

Without installing: put von.zip in roms/ and run ./VirtualOn.sh.

CONTROLS (gamepad): the arcade's twin sticks on the pad's two sticks
  Left stick / d-pad   the left lever        Right stick   the right lever
  LT  left shot        RT  right shot        LB  left turbo        RB  right turbo
  Start  start         View (Select)  the menu: display, sound, game, arcade settings and quit
  View + LB / RB  3D render scale / picture shape
  As in the arcade: both levers the same way to walk, one forward and one back to turn, both
  outwards to jump, both inwards to crouch; both triggers together for the centre weapon.
Keyboard: the left lever on the arrows (X shot, C turbo), the right lever on I/J/K/L (N shot,
M turbo), 1 start, Esc the menu.

Widescreen (16:9, 16:10, 21:9) widens the 3D; Display > Picture shape > 4:3 shows it as the arcade
did. Display > 3D zoom enlarges the 3D.

Settings, screenshots and log.txt are kept in this folder. LICENSES.txt lists the third-party
software it uses (MAME, SDL, RmlUi, FreeType, zlib, pl_mpeg, stb_image, SLJIT and the fonts).
