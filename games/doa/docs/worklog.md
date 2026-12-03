# Worklog (Dead or Alive)

## 2026-11-28

- `src/game.cpp`: MAME's `ROM_START( doa )` (Model 2B, Rev. C of 10 Jan 1997: program
  `epr-19379c/19380c`; `mpr-19312/19313` copied to 0x1c00000 of `main_data`; 32 MB of polygons that
  start at 0xff, `erase_ff`; no `copro_data`). The 317-0229 protection is the engine's
  `src/machine/prot0229.*` (MAME's 315-5838 compressor): the game checks its start-up string and
  boots first time; random games play.
- Boot record: IP 0xb0; code up to 0xfb34d. Recompiler map: static analysis (no unknown indirect
  jumps) + 7 coverage runs: 2097 functions; natively identical to the interpreter over 12,000 frames.
- Settings: the test mode's are in the 93C46 EEPROM ("S32A", its own sum; a copy of the image in RAM
  at 0x54fd20). The game works with a RAM copy: the coin setting at 0x54fce8, FREE PLAY = 15 (0x8ae8c,
  the COIN MODE page). The engine's `ram_coin` kind: free play (the PC way) writes it every frame; the
  EEPROM isn't touched.
- NATION (GAME MODE SETTINGS) at 0x54fd3e of the EEPROM image (0 Japan, 1 USA, 2 Export; 0x89bb8):
  with USA or Export the texts are in English. Extras > Region (USA by default).
- Raidou: the game builds its select grid in RAM (0x557a90: 0, 4, 5, 8, 2, 12, 6, 1, 0xff) and, when
  the word 0x557a84 is 1, adds a ninth place with Raidou (id 11) right of Gen Fu, with his own
  portrait, profile and column layout (0x14bcc). Extras > Raidou (on by default) sets it every frame.
  Checked in the game: the select (his profile in English), the fight as Raidou.
- The select's cursor bytes are at 0x557c04/0x557c05 (P1/P2); the place → fighter table is 0x557a90.
- The game binary: 57 fps on the i5-6500, the round clock and free play right, fights fill 16:9.

## 2026-12-02: every MAME version

- All of MAME's sets play: `doa` (2B Rev. C), `doab` (2B Rev. B, 6 Dec 1996), `doaa` (2A Rev. A),
  `doaab` (2A, 3 Nov 1996), `doaae` (2A Export, Rev. A). The common ROMs are the same (other names on
  the 2A board: found by CRC). The 2A sets need the engine's Model 2A board (`game::program::model2a`:
  the TGP back from vf2-recomp, docs/engine.md) and the TGP's tables (`opr-14742a/14743a`, in the
  version's ROM list). Checked: doaa against MAME 0.289 at frame 4500 of a random versus (the same
  picture; buffer, palette and tile RAM equal; work RAM within the same few dozen bytes Rev. C differs by).
- Each version has its recompiler map (`src/maps.cpp`): `m2dis analiza` with the coverage of three
  random versus games of 15,000 frames (`m2_script.py vs 1-3`), without `-p`/`-b` (the code's end isn't
  clear-cut: data at 0xc5xxx). 1,634-1,638 functions each; natively identical to the interpreter over
  8,005 frames of another random game, for all four.
- In every version but Rev. C the game's variables are 0x20 lower: the EEPROM image ("S32A") at
  0x54fd00, the coin setting at 0x54fcc8 (`program::coin_ram`), NATION at 0x54fd1e, Raidou's word at
  0x557a64, the select grid at 0x557a70 (found by the image's tag and the grid's bytes; the bytes
  around them compared). Extras uses the shift (`extras.cpp`). Checked in the game binary with doaa:
  free play with Start alone, Raidou at the select, the texts in English.
- **Menu > Arcade settings > Version** (the user's wish): the versions complete in the zip or in the
  other sets' zips beside it (`game::info::alt_zips`), or in a merged zip; choosing one saves
  `game_version` (settings.ini version 11) and starts the game again (`execv` of itself, Linux). The
  game also starts from `doab.zip`, `doaa.zip`... when there's no `doa.zip` in the ROM folder.

## 2026-12-02: Japan by default

- Extras > Region is Japan by default (the user's wish; settings.ini version 12). Widescreen checked in every region and
  version (Rev. C in Japan, USA and Export; doaa, doaab, doaae): the boot's screens, the title and the select without
  repeated tiles.

## 2026-12-03: the Deck's notes

- Extras > Region set to USA or Export: the first start was in Japanese. The engine set Extras' options only after the
  boot (the PC way's unseen one), and the game takes NATION from its EEPROM image there. The options are now set
  before the boot (`engine/src/host/main.cpp`, every game). Checked: USA shows PRESS START (Japan's is PUSH START) and
  English texts from the first start; all six games boot and start with their default Extras.
- "Start doesn't reach the select on the Deck": not reproduced on the PC, with the Deck's own build either
  (`DeadOrAlive-v0.4.1-steamdeck.tar.gz`, x86-64-v3) and a virtual pad or stick. On the board (m2run) Start takes at
  every frame of the attract, with FREE PLAY in the EEPROM or poked into RAM as the PC way does. Careful when testing:
  the unseen boot is 1200 frames (the program's WARNING isn't shortened for DOA), so presses before ~frame 1250 are
  lost; and VF2_KEYS sends key events, which Start (read from the keyboard's state) doesn't see.
- **Player 2's Start** (the Deck: its own controls are player 2 with another pad as player 1). With FREE PLAY the game
  ignores player 2's Start altogether, in the attract and to challenge (m2run: with FREE PLAY in the EEPROM or poked
  into RAM alike; with a credit it starts). `game::info::start2_credit`: the PC way, player 2's Start turns free play
  off for 40 frames (`model2a::pause_free_play`: the factory's coin setting, 0), inserts player 2's coin and presses
  Start 12 frames on. Checked in the game binary: player 2 alone from the attract to the select; player 1 playing and
  player 2 challenging (the versus select); on the Deck, Start to the select.
- The players in a game: 0x5043a8 (0 attract, 1 player 1, 2 player 2), 0x557c24 (0, 2, 4). Found, not used.
- **Widescreen: the fight's clock** (bottom right, x 411-484, y 357-378) stayed where 4:3 has it. A HUD zone moves it
  to the wide screen's edge with the same 11 px margin, not stretched; the attract's © TECMO, LTD. 1996 (x 303-484, y
  353-373) shares the band and goes with it. Checked at 16:9: a fight and the attract's demos.
