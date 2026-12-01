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

### Next

- The recompiler's map (coverage from random games, `m2_script.py vs`).
- "GO AGAINST OTHER PLAYER!" in the attract (the link's): an Extras option to hide it?
- Versus between two players: two boards linked, maybe through online play.
