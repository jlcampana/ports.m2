# Worklog (Sonic the Fighters)

## 2026-11-28

- `src/game.cpp`: MAME's `ROM_START( sfight )` (Japan; program `epr-19001/19002`; `copro_data` from
  `mpr-19015/19016`; 16 MB of polygons and of textures; `epr-19003/19004` copied over
  0x1100000-0x1f00000 of `main_data`). The set checks complete.
- Boots on the engine first time: warning, title, 3D attract mode; random games play through stage 1
  and 2. Natively and interpreted: identical frames logs.
- Boot record: PRCB 0x3c40, IP 0xb0; the code ends at 0xf2230 (the rest of the 1 MB is 0). Code from
  0xb0 (`m2dis -s b0 -c f2230`). Its compiler returns from `bal` with `bx (g14)`; jump tables
  scaled by 8; some routines read data placed after their call and return with `bx (r14)`.
- Arcade settings as VF2's (AM2): backup RAM 0x3300 (RAM copy at 0x59c300, base pointer at
  0x50016c). FREE PLAY is coin setting 26 at 0x24 (`0x1b70`: `cmpobne 26`), bit 1 of 0x20 clear.
- Characters (ROM 0x96300, internal ids): 0 SONIC, 1 TAILS, 2 AMY, 3 METAL, 4 FANG, 5 KUMA (Bark),
  6 KNUCKLE, 7 ESPIO, 8 EGGMAN, 9 EGGMANB, 10 BEAN, 11 EGG_ROB1, 16 HONEY (a name only?). The name
  entry's list (0x97c40) also has HONEY and SUPERSONIC.
- To check: some frames' shadows look jagged (compare with MAME).
- Recompiler map: static analysis + 7 coverage runs (attract, 4 random 1P games, 2 VS): 2266
  functions; natively identical to the interpreter over 12,000 frames of a game. Emulation ~8 ms a
  frame on an i5-6500 (+2.7 ms sound; the 3D on the GPU): 57.8 fps with the CPU 32% busy.
- Player blocks: pointers at 0x500804 (P1, 0x510d00) and 0x500808 (P2, 0x514100); the character id at
  +0x1b0 (+0x1b1 the chosen one, put back each stage; 0x53100c/0x531010 copies). Ids 26 and up are
  the alternate colours (a mirror match adds 26). The CPU's opponents: table 0x8f390 by stage
  (0x500054).
- The player select's grid: ROM table 0xdacac (Sonic, Tails, Fang, Bean, Bark, Espio, Amy, Knuckles;
  last index at 0xdacb4). Metal Sonic (3), Dr. Eggman (8, 9) and Eggman's robot (11) play fine as a
  player. Extras > Secret character / its place: the table in memory (src/extras.cpp). Checked:
  Metal Sonic from Fang's place, "NEXT MATCH METALSONIC vs KNUCKLES".
- Widescreen: the fight's window is 0 127 496 511 (sent once at boot and every frame); the engine's
  wide_frame was VF2's (its backdrop's scroll register) and filled the sides with the edge colour.
  Now generic (the 3D window widened): fights fill 16:9.
- v0.1.0 had no round time (the engine wrote VF2's settings into Sonic's block, see ports.m2's
  worklog). v0.1.1: fixed, and `fix_backup` (src/game.cpp) repairs a backup saved by v0.1.0.
- The user asked for the secret characters as places of their own, after the last fighter, with a "?"
  portrait of ours. Extras > Secret characters (on by default): the grid table moved to 0x1fff00 with
  Metal Sonic, Dr. Eggman and his robot after Knuckles (the 25 instructions reading the table and the
  9 reading its last index pointed there), the row's step from 7 to 5 tile columns (the 9 "mulo 7" of
  the select) so the 11 portraits fit (they overlap a column). The bosses had no small portrait (their
  frame list, 0xdaf3c[id], is Sonic's): a new list (0x1fff40) with graphic 0x3f0 (unused), its record
  in main_data 0xf4000 (6 x 6 tiles 0x3f80.., the char block 0x7f that the select leaves free, its
  palette 0x7f written with our colours) and the tiles drawn by `src/extras.cpp` (a "?", nothing from
  the ROM). Checked in m2run and the game: the select, the big name and model, the fight; with the
  option off the game is unchanged (4,000 frames identical).
