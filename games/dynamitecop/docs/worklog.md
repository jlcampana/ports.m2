# Dynamite Cop: worklog

## Starting the port (2026-12-02)

- MAME 0.289's `dynamcop` (Export, Model 2A CRX, the parent), `dyndeka2` (Dynamite Deka 2, Japan, 2A),
  `dynamcopb` / `dyndeka2b` (2B) and `dynamcopc` (USA, Model 2C: not supported, no 2C board). All MACHINE_NOT_WORKING
  in MAME, but they play there. The common ROMs are the same in all (other names on each board: by CRC); `main_data`
  is 0x2400000 in MAME's 2A sets, only 0x2000000 is mapped. The 315-5881 encryption (317-0236-COM, key 0x2c2a4a93):
  the engine's `prot5881` (MAME's device).
- It ran at once with only its `game::info`: the attract at frame 1500 is MAME's picture (2A), the 2B's at 3000 too.
  A random 2-player game (`m2_script.py vs 1`) against MAME 0.289 with the same inputs: frame 8000 pixel for pixel
  the same, 4500 but for a 13x5 spot; palette and tile RAM equal, work RAM within 5 bytes.
- **Free play** (`arcade_settings::eeprom_block`, AM1's kind): the test mode keeps its settings in the 93C46 EEPROM,
  "S32A" then a block from 0x08 to 0x2f repeated at 0x30: its sum at 0x08 is a CRC-16 (0x1021, bit by bit from
  0xdebdeb00, of 0x0a-0x2f and 8 more shifts, the high half; 0x4c280 in the Export program), COIN/CREDIT SETTING at
  0x10 from 0 (#27 FREEPLAY = 26) and 0x11 set to 1 with FREEPLAY (the test mode also writes the chutes' coins and
  credits, 0x13-0x15). Found setting it in COIN ASSIGNMENTS (7 SERVICE presses, TEST; 4 SERVICE, TEST 26 times;
  SERVICE 10 frames apart to move on after changing it), leaving and comparing the EEPROM; the sum's range by trying
  them. The game reads it at boot (an image at 0x513c00; the setting it plays by at 0x54d710: writing that alone isn't
  enough). Checked on all four versions: Start alone goes to PLAYER SELECT.
- **Recompiler maps**: coverage from three random versus games of 15,000 frames a version (`m2_script.py vs 1-3`),
  `m2dis analiza` without `-p`/`-b`: 1,377-1,409 functions each (`src/map.cpp` the 2A Export's, `src/maps.cpp` the
  others'). Checked: `m2run --frames-log` natively and `--interp`, 8,006 frames of another random game (seed 4)
  identical, all four versions.
- The game binary: free play with Start alone (player select, mission select), from `dyndeka2b.zip` alone too; 57.5
  frames/s on the i5-6500 (the board's rate). Widescreen: the engine's own rules (docs/worklog.md, 2026-12-02): the
  title is 2D alone (its sides black, its ground), the player select's tunnel is 3D and widens, its portraits not
  repeated.
- Buttons: Punch, Kick, Jump (INPUT_PORTS_START( dynamcop )); the Controls page says "Jump" (`guard_plain`).
- `unmapped accesses: w00f80000 x1` at boot.

### Next

- Try it on a Steam Deck.
