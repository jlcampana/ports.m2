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

- **Start did nothing (reported by the user, 2026-12-02; not their Xbox pad's fault): free play wasn't set.** The
  test mode writes COIN/CREDIT SETTING to two bytes of the EEPROM block, 0x24 and 0x2a (the game reads 0x2a), and the
  game works with a copy of the block in backup RAM ("SEGA.AM#3.VRON.": the same sum over 0x16-0x37 at 0x14, the
  setting at 0x2a and 0x30, the block again at 0x20c) and one in work RAM (0x502400, as the EEPROM). Found setting #3 in
  the test mode (m2run's script: `test`, `service`) and comparing the dumps; the backup's sum by trying every range.
  Free play now writes all three (`eeprom_layout::coin_at2`, `ram_image`, `game::info::backup_block`): the test mode
  shows #27 FREE PLAY. Even so the game starts only on a credit (a coin goes straight to MACHINE SELECT, FREE PLAY or
  not; the attract still says INSERT COIN(S)): the PC way, Start inserts a coin as well (`game::info::start_coin`).
  Checked with a virtual pad on a new data folder: Start, then the fight.
- `VF2_PAD_LOG=1`: the game logs every pad button and hat as SDL gives it (raw and mapped), and the window's focus.

### Next

- "GO AGAINST OTHER PLAYER!" in the attract (the link's): an Extras option to hide it?
- Versus between two players: two boards linked, maybe through online play.

## 2026-12-03: either pad plays

- The twin stick's player is either pad's: player 2's pad was ignored, so with two pads (a Steam Deck with another
  pad) the one taken as player 2 did nothing. Now each pad holds both levers and its Start is player 1's
  (`engine/src/host/main.cpp`, `read_inputs`). Checked: two virtual pads, the second's Start alone goes to MACHINE SELECT.
