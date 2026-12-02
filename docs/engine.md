# How a game sits on the engine

A game is a folder `games/<game>/`:

```
Makefile          M2 ?= ../../engine; GAME_TAG; GAME_EXE; GAME_DATA_SRC; GAME_SRC; include $(M2)/engine.mk
src/game.cpp      game::get(): the ROM set and what the engine needs to know (engine/src/game/game.h)
src/map.cpp       i960rec::map_text: the recompiler's address map (addresses only)
src/extras.cpp    the Extras options and their frame()/frame_after() hooks (secrets), if any
assets/icon/icon.png   ours, if SteamGridDB's (dist/art.conf's icon, fetched to build/icon/) can't be had
dist/game.conf    NAME, DIR, EXE, ZIP, ZIP_MATCH, COMMENT, SGDB, TAG (read by the package's scripts)
dist/art.conf     SteamGridDB CDN URLs (engine/tools/art/sgdb-urls.sh <id> > dist/art.conf); the icon's may
                  carry #crop=x0,y0,x1,y1 (engine/tools/art/fetch-icon.sh)
dist/README.txt   the package's README
dist/extra/       copied into the package as it is (Last Bronx: convert-intro.sh)
docs/worklog.md   the game's own log
```

Its versions are tags `<GAME_TAG>-vX.Y.Z`; the builds take the latest one (without the prefix).

## game::info (src/game/game.h)

- Names: MAME set id, title, binary name, zip name, the player's data folder name.
- ROMs: region sizes, program versions (the first complete one in the zip is used), the common
  ROMs, `ROM_COPY`s, as in MAME's `ROM_START`. A program version (`game::program`) can be a **Model
  2A** board's (`model2a`: the copro is a TGP, MB86234, with its tables in `COPRO_TABLES` among the
  version's ROMs; textures, luma RAM and the UART where the 2A has them; FIFOs 8 deep) instead of a 2B's
  (a SHARC), have its own recompiler map (`map`) and its own `coin_ram`. `alt_zips`: the game's other
  MAME sets; the ROM folder is searched for them when the game's own zip isn't there, and the version
  chosen in Menu > Arcade settings > Version is loaded from them (or from a merged zip) by CRC; the
  choice (`game_version` in settings.ini) starts the game again.
- Board: `geo_mesh` (Last Bronx), `prot_0229` (Dead or Alive), `prot_5881` (the 315-5881 encryption's key:
  Dynamite Cop; `src/machine/prot5881.*`, MAME's device at 0x01d80000-0x01d9ffff).
- Display: `training_room` (Display > Stage: the engine's training room, checked in the game), `in_fight` (it only
  while this says the game is in a fight: a ranking or a story scene with fighters on a stage stays as it is).
- Controls: `guard_name` (the third button's name; `guard_plain`: it isn't a guard at all, Dynamite Cop's
  Jump), `twin_stick` (Virtual-On): one player with two levers, IN1 the left and IN2 the right;
  player 1's pad drives both (its two sticks, LT/RT the shots, LB/RB the turbos), the keyboard's
  player 1 and 2 keys the left and right lever.
- Arcade settings: `backup_vf2` (AM2's block at 0x3300 of backup RAM with CRC-16: VF2, Sonic the
  Fighters, Fighting Vipers), `eeprom_s32` (the 93C46 "S32Ai!" block: Last Bronx) or `ram_coin` (a byte
  of the game's RAM copy, written every frame: Dead or Alive), `eeprom_block` (an AM3 block in the
  EEPROM described by `eeprom`: its header, its sum's place and range, its copy, the coin byte;
  the sum's table found in the program when `crc_table` is 0: Virtual-On; or AM1's, `crc16`: a bitwise
  CRC-16, the coin setting from 0 (`coin_add`), a FREE PLAY byte (`free_at`), the block repeated from
  `copy_from`: Dynamite Cop), `free_play_coin` (the coin
  setting that is FREE PLAY) and `assign_end`. The engine uses them for Free play (the PC way of
  playing); everything else is in the game's own test mode (Menu > Arcade > Service menu).
- Extras: `options` (saved in settings.ini by key), `frame(model2a&, values)` at the start of every
  board frame and `frame_after` at its end, to poke RAM (`model2a::poke32/poke8/peek32`,
  `player_input`) or the ROM in memory (`rom32/set_rom32/set_data8`, then `rom_code_changed` so the
  recompiler redoes what changed). `engine/src/game/portrait.h` draws a portrait of our own (the "?")
  in a char block the game leaves free.
- `hud_zones` (Display > HUD at the edges: in a wide fight, the HUD's pieces taken to the picture's
  sides, a bar stretched with its ends kept; Last Bronx),
- `wide_2d` (when the tile layers carry on to the sides of a wide frame), `guard_name` (the guard
  button's name on the controls page), `fix_backup` (repairs a saved backup), `has_intro` /
  `intro_caption` (a player's intro video, Last Bronx).

## The recompiler's map

Without a map the game still runs exactly the same (code the map doesn't know is interpreted), only
slower. To make one:

```sh
build/bin/m2romset roms/<set>.zip build/rom                       # build/rom/maincpu.bin
python3 ../../engine/tools/m2_script.py 1p 1 30000 > build/cov/s_1p_1.txt   # random games
build/bin/m2run roms/<set>.zip 30000 --interp --sound --script build/cov/s_1p_1.txt --cov build/cov/c_1p_1.txt
build/bin/m2dis build/rom/maincpu.bin analiza -p -b -s <code start> -c <code end> -m src/map.cpp build/cov/c_*.txt
```

Check it with `m2run --frames-log` natively and with `--interp`: the logs must be identical.
