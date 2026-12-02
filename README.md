# ports.m2

Native Linux / Steam Deck ports of SEGA **Model 2** arcade games, and the engine they share.

It is not an emulator: each game's i960 program is recompiled to native code from the player's own
ROM when the game starts, and the rest of the board (SHARC coprocessor, geometrizer, renderer,
System 24 tiles, 68000 + SCSP sound, protection chips) runs on code ported from MAME. The host (SDL3
window, Vulkan 3D through SDL_GPU, gamepads, the in-game menu, widescreen) comes from
[vf2-recomp](https://github.com/mr-finster/vf2-recomp) by mr-finster.

> An unofficial fan project: not made, approved or supported by SEGA or Tecmo.
> **No game files are included** in this repository or in any package.

## Games

| Game | Folder | MAME set | Releases |
| --- | --- | --- | --- |
| Sonic the Fighters | [games/sonicfighters](games/sonicfighters) | `sfight` | tags `sonicfighters-v*` |
| Fighting Vipers | [games/fvipers](games/fvipers) | `fvipers` | tags `fvipers-v*` |
| Dead or Alive | [games/doa](games/doa) | `doa` | tags `doa-v*` |
| Last Bronx | [games/lastbronx](games/lastbronx) | `lastbrnx` | tags `lastbronx-v*` |
| Virtual-On | [games/virtualon](games/virtualon) | `von` | tags `virtualon-v*` |
| Dynamite Cop | [games/dynamitecop](games/dynamitecop) | `dynamcop` | tags `dynamitecop-v*` |

Every [release](https://github.com/jlcampana/ports.m2/releases) has a Steam Deck package and a
generic Linux one; each game's README tells which ROMs it needs and how to install it. Earlier
releases are in the games' old repositories (now archived): ports.sonicfighters, ports.fvipers,
ports.doa, ports.lastbronx.

## Layout

| Path | What |
| --- | --- |
| `engine/src`, `engine/third_party`, `engine/assets` | The engine: i960 recompiler, Model 2B board, renderer, sound, SDL3 host and menu |
| `engine/engine.mk` | The build, included by each game's Makefile |
| `engine/tools/linux/` | `deps.sh` (build dependencies for Fedora, Debian/Ubuntu, Arch, openSUSE) and `build.sh` |
| `engine/tools/deck/` | `deps.sh` (podman/docker and the build image), `build.sh` (the Steam Deck package), `sdp-package.sh` (a package with your own ROM, for local installs over the network) |
| `engine/tools/docker/Dockerfile` | The build image: Valve's Steam Runtime 3 "sniper" SDK with SDL3 and FreeType |
| `engine/tools/release/` | Packaging (`container.sh`, `inside.sh`), the player's `install.sh` and `steam-art.py` |
| `engine/tools/art/sgdb-urls.sh` | Picks a game's SteamGridDB artwork and writes its URLs (`dist/art.conf`) |
| `games/<game>/` | A game: `src/` (its ROM set, recompiler map, Extras), `dist/` (package details), `assets/icon`, `docs/` |
| `docs/` | How a game sits on the engine (`engine.md`), the work log, hardware notes |

## Building a game

```sh
cd games/sonicfighters                  # or fvipers, doa, lastbronx, virtualon, dynamitecop
../../engine/tools/linux/deps.sh        # once: compiler, SDL3, FreeType...
../../engine/tools/linux/build.sh       # build/bin/<game> for this PC
../../engine/tools/deck/deps.sh         # once: podman and the Steam Runtime build image
../../engine/tools/deck/build.sh        # build/release/<Game>-<version>-steamdeck.tar.gz
../../engine/tools/linux/build.sh --release   # build/release/<Game>-<version>-linux-x86_64.tar.gz
```

The version comes from the game's latest tag (`sonicfighters-v0.3.0` → `v0.3.0`).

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
is listed in `engine/third_party/README.md`. The games are © SEGA / Koei Tecmo.
