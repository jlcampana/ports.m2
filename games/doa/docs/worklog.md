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
