# ports.m2

The shared engine and tools behind native Linux / Steam Deck ports of SEGA **Model 2** arcade games.

It is not an emulator: each game's i960 program is recompiled to native code from the player's own
ROM when the game starts, and the rest of the board (SHARC coprocessor, geometrizer, renderer,
System 24 tiles, 68000 + SCSP sound) runs on code ported from MAME. The host (SDL3 window, Vulkan
3D through SDL_GPU, gamepads, the in-game menu, widescreen) comes from
[vf2-recomp](https://github.com/mr-finster/vf2-recomp) by way of
[Last Bronx Recomp](https://github.com/jlcampana/recomp.lastbronx), the first port built this way.

> An unofficial fan project: not made, approved or supported by SEGA or Tecmo.
> **No game files are included** in this repository or in any package.

## Games

| Game | Repository | MAME set |
| --- | --- | --- |
| Sonic the Fighters | [ports.sonicfighters](https://github.com/jlcampana/ports.sonicfighters) | `sfight` |
| Fighting Vipers | [ports.fvipers](https://github.com/jlcampana/ports.fvipers) | `fvipers` |
| Dead or Alive | [ports.doa](https://github.com/jlcampana/ports.doa) | `doa` |
| Last Bronx (sample, `games/lastbronx`) | [recomp.lastbronx](https://github.com/jlcampana/recomp.lastbronx) | `lastbrnx` |

Each game repository has this one as a git submodule (`m2/`) and only adds what is its own: its ROM
set, the recompiler's address map, its Extras (secrets), its icon and its package details. See
[docs/engine.md](docs/engine.md).

## What's here

| Path | What |
| --- | --- |
| `src/`, `third_party/`, `assets/` | The engine: i960 recompiler, Model 2B board, renderer, sound, SDL3 host and menu |
| `engine.mk` | The build, included by each game's Makefile |
| `games/lastbronx/` | A sample game (Last Bronx) to build and test the engine on its own: `make` |
| `tools/linux/` | `deps.sh` (build dependencies for Fedora, Debian/Ubuntu, Arch, openSUSE) and `build.sh` |
| `tools/deck/` | `deps.sh` (podman/docker and the build image) and `build.sh` (the Steam Deck package) |
| `tools/docker/Dockerfile` | The build image: Valve's Steam Runtime 3 "sniper" SDK with SDL3 and FreeType |
| `tools/release/` | Packaging (`container.sh`, `inside.sh`), the player's `install.sh` and `steam-art.py` |
| `tools/art/sgdb-urls.sh` | Picks a game's SteamGridDB artwork and writes its URLs (`dist/art.conf`) |
| `tools/m2_script.py` | Input scripts for headless runs (random 1P/VS games) |
| `m2run`, `m2dis`, `m2romset`, `sharcdis` | Headless runner, i960 disassembler/analyser, ROM checker, SHARC disassembler |

## Building a game

From a game's repository (after `git submodule update --init`):

```sh
m2/tools/linux/deps.sh          # once: compiler, SDL3, FreeType...
m2/tools/linux/build.sh         # build/bin/<game> for this PC
m2/tools/deck/deps.sh           # once: podman and the Steam Runtime build image
m2/tools/deck/build.sh          # build/release/<Game>-<version>-steamdeck.tar.gz
m2/tools/linux/build.sh --release   # build/release/<Game>-<version>-linux-x86_64.tar.gz
```

## Installing a package (Steam Deck or desktop Linux)

```sh
tar xzf <Game>-*-steamdeck.tar.gz && cd <Game>
./install.sh --rom /path/to/<set>.zip
```

`install.sh` copies the game to `~/Games/<Game>` (on the Deck it offers the SD card), adds it to
Steam as a native non-Steam game and downloads its SteamGridDB artwork (cover, header, hero, logo,
icon). It works on the Deck (Steam open, `steamos-add-to-steam`) and on desktop distributions such
as Fedora with Steam installed natively or as a Flatpak (Steam must be closed; for the Flatpak it
also grants Steam access to the game's folder).

## License

MIT (`LICENSE`), as vf2-recomp. MAME's code keeps its BSD-3-Clause license; other third-party code
is listed in `third_party/README.md`. The games are © SEGA / Tecmo.
