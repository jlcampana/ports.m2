# Virtual-On: worklog

## Starting the port (2026-12-01)

- MAME 0.289 marks `von` MACHINE_NOT_WORKING but it boots and plays against the CPU there. Model 2B
  CRX like Last Bronx (a SHARC; `copro_data` 0x400000 read by it). It ran at once on the engine with
  only its `game::info` (no map yet): the board's boot, the attract and a fight as in MAME (a small
  drift in time, as Sonic's: 74"24 against 74"26, the CPU then plays otherwise).
- **Twin sticks** (`game::info::twin_stick`): IN1 is the left lever (0x01 shot, 0x02 turbo, the
  directions as VF2's), IN2 the right one (MAME's INPUT_PORTS `von`). Player 1's pad drives both: the
  left stick or d-pad and the right stick, LT/RT the shots, LB/RB the turbos (fixed, not the Controls
  page's buttons); player 2's pad isn't used; on the keyboard player 1's keys are the left lever and
  player 2's the right. Checked with a virtual pad: RT taps fire the beam rifle. The game wants a new
  press: a trigger held from before the fight fires nothing.
- **Free play** (`arcade_settings::eeprom_block`): its test mode's settings are in the EEPROM in
  AM3's block, as Last Bronx's ("SEGAMSB4" instead of "S32Ai!"): the sum at 0x08 over 0x0c-0x31
  (38 bytes, the same routine and table as Last Bronx: seed 0xdebdeb00, the table at 0x2f20 in the
  Export program, found in the program by the engine), the block repeated at 0x3c. COIN/CREDIT
  SETTING is 0x24 (1-27, #27 FREE PLAY). Found setting it in the test mode and comparing.
- Tests: the PC's own Xbox pad (`045e:0b4e`) takes player 1 before a virtual one:
  `SDL_GAMECONTROLLER_IGNORE_DEVICES=0x045e/0x0b4e`. `VF2_PAD_KEYS` counts pads from 1.

- **The recompiler's map** (`src/map.cpp`): coverage from three random games of 30,000 frames
  (`m2_script.py vs`: both levers at random), `m2dis analiza -p -b -c f6b40` (the code ends at
  0xf6b34, data after it): 2,895 functions, 162,603 instructions, 13 indirect jumps left to the
  interpreter. Checked: `m2run --frames-log` natively and with `--interp`, 30,001 frames identical.
  In a fight a frame runs in ~5 ms and draws in ~2 ms at 2x on the i5-6500 (Last Bronx: ~2.8 ms).
- `unmapped accesses: w01400000`: the game writes there (~1 a frame); MAME doesn't map it either.

### Next

- "GO AGAINST OTHER PLAYER!" in the attract (the link's): an Extras option to hide it?
- Versus between two players: two boards linked, maybe through online play.
