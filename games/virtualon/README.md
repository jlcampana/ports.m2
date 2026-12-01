# Virtual-On Recomp

**Cyber Troopers Virtual-On** (SEGA AM3, 1995, Model 2B CRX) as a native game for Linux and the Steam
Deck, on the shared Model 2 engine of [ports.m2](https://github.com/jlcampana/ports.m2) (`engine/`):
the board's i960 program recompiled to native code from your ROM, and the rest of the board (SHARC,
geometrizer, renderer, tiles, sound) as our own code or ported from MAME.

> An unofficial fan project: not made, approved or supported by SEGA.
> **No game files are included**: you need your own dump of the arcade game.

You play against the CPU. In the arcade each cabinet is one player with two levers, and two players
fight on two linked cabinets ("Twin"); one board on its own plays the CPU.

## ROMs

MAME's **`von`** set (`von.zip`, Export):

| What | Files (MAME names) |
| --- | --- |
| i960 program (Export) | `epr-18832.15`, `epr-18833.16` (+ `epr-18666.13`, `epr-18667.14`) |
| Data, copro data, 3D, textures, sound (shared) | `mpr-18648.11` … `mpr-18663.30`, `epr-18670.31` |

The **USA** (`epr-18828b/18829b`, `vonu`) or **Japan** (`epr-18664b/18665b`, `vonj`) revision B
programs work too if they're in the zip. The communication board's program (`epr-18643a.7`) isn't
used. Files are recognised by their CRC.

## Controls

The twin sticks on a pad's two sticks: the left lever on the left stick (or the d-pad), the right
lever on the right stick; LT and RT the levers' shots, LB and RB their turbo buttons. On the keyboard,
player 1's keys are the left lever and player 2's the right one (`game::info::twin_stick`).

## Building

```sh
cd ports.m2/games/virtualon
../../engine/tools/linux/deps.sh
../../engine/tools/linux/build.sh             # build/bin/virtualon
build/bin/virtualon /path/to/von.zip
```

Packages: as the other games of ports.m2 (`engine/tools/docker/`, `engine/tools/deck/sdp-package.sh`).
