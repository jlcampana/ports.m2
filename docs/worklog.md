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
