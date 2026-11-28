# Worklog

## 2026-11-28

- Goal (`objetivo.md`): Sonic the Fighters, Fighting Vipers and Dead or Alive as Last Bronx was
  done, sharing one engine. Decisions: a common engine in this repo, each game with it as a
  submodule; Extras unlock the games' secrets; Sonic first.
- All three ROM sets are **Model 2B CRX** (SHARC), like Last Bronx: `sfight`, `fvipers` (Rev. D) and
  `doa` (Rev. C, Model 2B with the 317-0229 protection; `doaa/doaab/doaae` are the Model 2A sets,
  `doapp` is PlayStation hardware). MAME flags `sfight` and `fvipers` MACHINE_NOT_WORKING.
- Imported Last Bronx's tree (`~/Projects/ports.lastbronx`, commit f53a510). Its documents are in
  `docs/lastbronx/`.
- `src/game/game.h`: what a game provides (`game::get()`). `src/host/romset.cpp` builds the regions
  from it. `engine.mk` replaces the Makefile (`$(M2)` prefix, engine objects in `build/obj/m2/`,
  the game's in `build/obj/game/`). Last Bronx is the sample game in `games/lastbronx/`; its
  3000-frame run is identical to the original port's (frames log and picture).
- The 13 languages' texts take `{game}`, `{zip}` and `{set}` (filled from `game::get()`);
  `main.cpp` takes names, zip and data folder from the game. Last Bronx's Red Eye and joke weapons
  became generic Extras options (`game::option`, `frame()` hook, `m2run --opt N=V`).
- Arcade settings: Sonic keeps them like VF2 (backup RAM 0x3300, CRC-16 from the counter to 0x2e;
  GAME ASSIGNMENT 0x3340-0x335f with its CRC at 0x3302; the game name stored as 32-bit words
  reversed, "SONICTHEFIGHTER "; a RAM copy at 0x59c300). FREE PLAY is coin setting 26 (0x1b70:
  `cmpobne 26`), with bit 1 of 0x3320 clear. Checked: "FREE PLAY" on screen.
- Sonic the Fighters boots on the engine first time: warning, title, 3D attract mode, and random
  games play through stage 1 and 2 (`tools/m2_script.py`). The i960 natively and interpreted give
  identical frames logs (3000 frames). To check: shadows look jagged in some frames (compare with
  MAME).
- `m2dis` (was `lbdis`): `-s` sets where code may start (Sonic's boot is at 0xb0); `bx (g14)` counts
  as a leaf return (Sonic's compiler returns from `bal` that way).
- Tools: `tools/docker/Dockerfile` (sniper SDK + SDL3 + FreeType) used by
  `tools/release/container.sh`; `install.sh` reads `game.conf`/`art.conf` and grants the Flatpak
  Steam access to the game's folder (this PC's Steam is the Flatpak);
  `tools/art/sgdb-urls.sh` picks the SteamGridDB URLs with the API key (from
  `~/Projects/steamdeck.ports/local.conf`); `make_icon.py` draws letters on a faceted tile.
- Removed what only VF2 or other platforms used: netplay tests and fuzzers, Mac/Windows/Android
  tools.
