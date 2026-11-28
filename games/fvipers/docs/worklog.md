# Worklog (Fighting Vipers)

## 2026-11-28

- `src/game.cpp`: MAME's `ROM_START( fvipers )` (Rev. D: program `epr-18604d..18607d`, data
  `epr-18608d..18611d` with their `ROM_COPY`s; `copro_data` `mpr-18622/18623`, the same as Sonic's).
  Boots on the engine first time; random games play.
- Boot record: PRCB 0x4880, IP 0xb0; code up to 0x7c328 (`m2dis -s b0 -c 7c328`).
- Built on VF2's engine: the settings block in backup RAM even says "VIRTUA FIGHTER 2" (length 0x12);
  GAME ASSIGNMENT 0x3340-0x335c (CRC at 0x3302, as VF2). FREE PLAY is coin setting 26 (0x27bc:
  `cmpobne 26`).
- Player blocks at 0x500804/0x500808 (0x510c00, 0x512c00), the fighter's id at +0x1b0 (+0x1b1 the
  chosen one). Ids: 0 Jane, 1 Grace, 2 Honey, 3 Tokio, 4 Bahn, 5 Picky, 6 Raxel, 7 Sanman, 8 Mahler,
  9 B.M., 10 Sonic (a hidden model, with its select logo but no HUD name), 11 a fighter in white (no
  name). Game mode at 0x500030: 5 the select, 7 the fight's introduction, 9 the fight.
- Extras > Secret character (Mahler, B.M., Sonic) in the place of a chosen fighter: the id swapped
  while the select shows that fighter and in mode 7 (`src/extras.cpp`; in mode 7 only it's too late:
  the name and some parts are loaded already). Checked: select portrait, name and fight for all
  three.
- Recompiler map: static analysis + 7 coverage runs: 1778 functions; natively identical to the
  interpreter over 12,000 frames of a game. The game binary: 57 fps, the round clock and free play
  right, fights fill 16:9 (the select's sides repeat bits of the grid: to look at).
- The user asked for the secret characters as places of their own (after the last fighter, a "?"
  portrait). Extras > Secret characters (on by default): the grid table (data ROM 0x64252a4, last
  index at 0x64252ae) moved to 0x020f5300 with Mahler, B.M. and Sonic after Picky (29 + 11
  instructions pointed there), the row's step from 7 to 5 tile columns (9 "mulo 7"; the 7 x 9
  portraits overlap two columns), the three ids' graphics (0x642557c normal, 0x642553c highlighted)
  to graphic 0x3f0 (record at 0x020f5400: FV's records have a mode word after the base, 1 = 16-bit
  entries), a "?" drawn by m2portrait in char block 0x7f. The game's own data has a profile for
  Sonic ("SONIC & TAILS"). With free play the select runs in mode 3, not 5. Checked in m2run and the
  game; with the option off the game is unchanged (4,000 frames identical).
- Widescreen at the select (reported by the user): its sides repeated bits of the grid. The engine
  carried the tile layers on to the sides of every wide frame (right for a fight's panorama); the
  select is a wide frame too (its 3D fighter's window is full width). `wide_2d` (src/extras.cpp): only
  in fights (mode 9). v0.2.1.
