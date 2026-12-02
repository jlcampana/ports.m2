# Dead or Alive Recomp

**Dead or Alive** (Tecmo, 1996, on SEGA's Model 2B CRX) as a native game for Linux and the Steam
Deck. The arcade's i960 program is recompiled to native code from your ROM when the game starts; the
rest of the board (SHARC, 3D, tiles, sound, the 317-0229 protection) runs on the shared Model 2
engine, [ports.m2](https://github.com/jlcampana/ports.m2) (this game lives in its `games/doa/`) (code from MAME and
[vf2-recomp](https://github.com/mr-finster/vf2-recomp)).

> An unofficial fan project: not made, approved or supported by Tecmo / Koei Tecmo or SEGA.
> **No game files are included**: you need your own dump of the arcade game.

## ROMs

MAME's **`doa`** set (`doa.zip`, Dead or Alive, Model 2B, Revision C), or any of its clones: `doab`
(Model 2B, Revision B), `doaa` (Model 2A, Revision A), `doaab` (Model 2A) and `doaae` (Model 2A,
Export). Files are recognised by their CRC, not their names; the billboard ROM (`epr-18022.ic2`) isn't
needed. The game reads `roms/doa.zip` next to the program (or, without it, `doab.zip`, `doaa.zip`...);
if there's none, it lets you pick one with a file picker. With several sets beside each other (or a
merged `doa.zip`), **Menu > Arcade settings > Version** chooses which one plays (the game starts again).

## Playing (releases)

[Releases](https://github.com/jlcampana/ports.m2/releases) (tags `doa-v*`) has two packages:
`DeadOrAlive-<version>-steamdeck.tar.gz` (tuned for the Deck's CPU) and
`DeadOrAlive-<version>-linux-x86_64.tar.gz` (any x86-64 Linux with Vulkan).

```sh
tar xzf DeadOrAlive-*-steamdeck.tar.gz
cd DeadOrAlive
./install.sh --rom /path/to/doa.zip
```

`install.sh` copies the game to `~/Games/DeadOrAlive` (on the Deck it offers the SD card), adds it to
**Steam** as a native game (no Proton) with its
[SteamGridDB](https://www.steamgriddb.com/game/37548) artwork (downloaded at install time) and, on a
PC, to the applications menu. It works on the Steam Deck and on desktop Linux such as Fedora (Steam
native or Flatpak; close Steam first on a PC).

## Building

```sh
git clone https://github.com/jlcampana/ports.m2.git
cd ports.m2/games/doa
../../engine/tools/linux/deps.sh              # dependencies (Fedora, Debian/Ubuntu, Arch, openSUSE)
../../engine/tools/linux/build.sh             # build/bin/deadoralive
build/bin/deadoralive /path/to/doa.zip

../../engine/tools/deck/deps.sh               # podman/docker + the Steam Runtime build image
../../engine/tools/deck/build.sh              # build/release/DeadOrAlive-<v>-steamdeck.tar.gz
../../engine/tools/linux/build.sh --release   # build/release/DeadOrAlive-<v>-linux-x86_64.tar.gz
```

## Features

- Gamepads and keyboard, remappable (Punch, Kick, Hold and their combinations).
- Widescreen (16:9, 16:10, 21:9 or the window's shape): the 3D is widened, the HUD stays 4:3.
- Free play by default (Menu > Arcade), and the arcade's own test mode.
- Extras: Raidou, the final boss, playable in his own place at the player select (the game's own,
  right of Gen Fu); the region (Japan, USA, Export: the language of the texts; Japan by default).

## License

MIT (`../../LICENSE`). The engine's third-party code is listed in `../../engine/third_party/README.md`.
Dead or Alive is © Koei Tecmo.
