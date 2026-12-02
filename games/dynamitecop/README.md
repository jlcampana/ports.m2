# Dynamite Cop Recomp

**Dynamite Cop** (SEGA AM1, 1998; **Dynamite Deka 2** in Japan, on SEGA's Model 2A CRX) as a native
game for Linux and the Steam Deck. The arcade's i960 program is recompiled to native code from your
ROM when the game starts; the rest of the board (the TGP or the SHARC, 3D, tiles, sound, the 315-5881
encryption) runs on the shared Model 2 engine, [ports.m2](https://github.com/jlcampana/ports.m2) (this
game lives in its `games/dynamitecop/`) (code from MAME and [vf2-recomp](https://github.com/mr-finster/vf2-recomp)).

> An unofficial fan project: not made, approved or supported by SEGA.
> **No game files are included**: you need your own dump of the arcade game.

## ROMs

MAME's **`dynamcop`** set (`dynamcop.zip`, Export, Model 2A), or any of its clones: `dyndeka2`
(Dynamite Deka 2, Japan, Model 2A), `dynamcopb` (Export, Model 2B) and `dyndeka2b` (Japan, Model 2B).
The USA Model 2C set (`dynamcopc`) isn't supported: the engine has no Model 2C board. Files are
recognised by their CRC, not their names; the billboard ROM (`epr-18022.ic2`) and the 2A video board's
ROMs aren't needed. The game reads `roms/dynamcop.zip` next to the program (or, without it,
`dyndeka2.zip`, `dynamcopb.zip`...); if there's none, it lets you pick one with a file picker. With
several sets beside each other (or a merged `dynamcop.zip`), **Menu > Arcade settings > Version**
chooses which one plays (the game starts again).

## Playing (releases)

[Releases](https://github.com/jlcampana/ports.m2/releases) (tags `dynamitecop-v*`) has two packages:
`DynamiteCop-<version>-steamdeck.tar.gz` (tuned for the Deck's CPU) and
`DynamiteCop-<version>-linux-x86_64.tar.gz` (any x86-64 Linux with Vulkan).

```sh
tar xzf DynamiteCop-*-steamdeck.tar.gz
cd DynamiteCop
./install.sh --rom /path/to/dynamcop.zip
```

`install.sh` copies the game to `~/Games/DynamiteCop` (on the Deck it offers the SD card), adds it to
**Steam** as a native game (no Proton) with its
[SteamGridDB](https://www.steamgriddb.com/game/37870) artwork (downloaded at install time) and, on a
PC, to the applications menu. It works on the Steam Deck and on desktop Linux such as Fedora (Steam
native or Flatpak; close Steam first on a PC).

## Building

```sh
git clone https://github.com/jlcampana/ports.m2.git
cd ports.m2/games/dynamitecop
../../engine/tools/linux/deps.sh              # dependencies (Fedora, Debian/Ubuntu, Arch, openSUSE)
../../engine/tools/linux/build.sh             # build/bin/dynamitecop
build/bin/dynamitecop /path/to/dynamcop.zip

../../engine/tools/deck/deps.sh               # podman/docker + the Steam Runtime build image
../../engine/tools/deck/build.sh              # build/release/DynamiteCop-<v>-steamdeck.tar.gz
../../engine/tools/linux/build.sh --release   # build/release/DynamiteCop-<v>-linux-x86_64.tar.gz
```

## Features

- One or two players, on gamepads and keyboard, remappable (Punch, Kick, Jump and their combinations).
- Widescreen (16:9, 16:10, 21:9 or the window's shape): the 3D is widened, the HUD stays 4:3.
- Free play by default (Menu > Arcade): Start alone starts; and the arcade's own test mode.
- Every MAME version but the Model 2C one, chosen in Menu > Arcade settings > Version.

## License

MIT (`../../LICENSE`). The engine's third-party code is listed in `../../engine/third_party/README.md`.
Dynamite Cop is © SEGA.
