# Sonic the Fighters Recomp

**Sonic the Fighters** (SEGA AM2, 1996, Model 2B CRX) as a native game for Linux and the Steam
Deck. The arcade's i960 program is recompiled to native code from your ROM when the game starts;
the rest of the board (SHARC, 3D, tiles, sound) runs on the shared Model 2 engine,
[ports.m2](https://github.com/jlcampana/ports.m2) (this game lives in its `games/sonicfighters/`) (code from MAME and
[vf2-recomp](https://github.com/mr-finster/vf2-recomp)).

> An unofficial fan project: not made, approved or supported by SEGA.
> **No game files are included**: you need your own dump of the arcade game.

## ROMs

MAME's **`sfight`** set (`sfight.zip`, Sonic the Fighters, Japan). Files are recognised by their
CRC, not their names; the billboard ROM (`epr-18022.ic2`) isn't needed. The game reads
`roms/sfight.zip` next to the program; if it isn't there, it lets you pick it with a file picker.

## Playing (releases)

[Releases](https://github.com/jlcampana/ports.m2/releases) (tags `sonicfighters-v*`) has two packages:
`SonicTheFighters-<version>-steamdeck.tar.gz` (tuned for the Deck's CPU) and
`SonicTheFighters-<version>-linux-x86_64.tar.gz` (any x86-64 Linux with Vulkan).

```sh
tar xzf SonicTheFighters-*-steamdeck.tar.gz
cd SonicTheFighters
./install.sh --rom /path/to/sfight.zip
```

`install.sh` copies the game to `~/Games/SonicTheFighters` (on the Deck it offers the SD card),
adds it to **Steam** as a native game (no Proton) with its
[SteamGridDB](https://www.steamgriddb.com/game/29859) artwork (downloaded at install time) and, on
a PC, to the applications menu. It works on the Steam Deck and on desktop Linux such as Fedora
(Steam native or Flatpak; close Steam first on a PC).

## Building

```sh
git clone https://github.com/jlcampana/ports.m2.git
cd ports.m2/games/sonicfighters
../../engine/tools/linux/deps.sh              # dependencies (Fedora, Debian/Ubuntu, Arch, openSUSE)
../../engine/tools/linux/build.sh             # build/bin/sonicfighters
build/bin/sonicfighters /path/to/sfight.zip

../../engine/tools/deck/deps.sh               # podman/docker + the Steam Runtime build image
../../engine/tools/deck/build.sh              # build/release/SonicTheFighters-<v>-steamdeck.tar.gz
../../engine/tools/linux/build.sh --release   # build/release/SonicTheFighters-<v>-linux-x86_64.tar.gz
```

## Features

- Gamepads and keyboard, remappable (Punch, Kick, Barrier and their combinations).
- Widescreen (16:9, 16:10, 21:9 or the window's shape): the 3D is widened, the HUD stays 4:3.
- Free play by default (Menu > Arcade), and the arcade's own test mode.
- Extras: the arcade's bosses as playable fighters: Metal Sonic, Dr. Eggman and his robot get their own places
  at the player select, after Knuckles.

## License

MIT (`../../LICENSE`). The engine's third-party code is listed in `../../engine/third_party/README.md`.
Sonic the Fighters is © SEGA.
