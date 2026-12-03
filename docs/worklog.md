# Worklog

## 2026-11-28

- Goal (`objetivo.md`): Sonic the Fighters, Fighting Vipers and Dead or Alive as Last Bronx was
  done, sharing one engine. Decisions: a common engine in this repo, each game with it as a
  submodule; Extras unlock the games' secrets; Sonic first.
- All three ROM sets are **Model 2B CRX** (SHARC), like Last Bronx: `sfight`, `fvipers` (Rev. D) and
  `doa` (Rev. C, Model 2B with the 317-0229 protection; `doaa/doaab/doaae` are the Model 2A sets,
  `doapp` is PlayStation hardware). MAME flags `sfight` and `fvipers` MACHINE_NOT_WORKING.
- Imported Last Bronx's tree (`~/Projects/ports.lastbronx`, commit f53a510). Its documents are in
  `docs/lastbronx/`.
- `src/game/game.h`: what a game provides (`game::get()`). `src/host/romset.cpp` builds the regions
  from it. `engine.mk` replaces the Makefile (`$(M2)` prefix, engine objects in `build/obj/m2/`,
  the game's in `build/obj/game/`). Last Bronx is the sample game in `games/lastbronx/`; its
  3000-frame run is identical to the original port's (frames log and picture).
- The 13 languages' texts take `{game}`, `{zip}` and `{set}` (filled from `game::get()`);
  `main.cpp` takes names, zip and data folder from the game. Last Bronx's Red Eye and joke weapons
  became generic Extras options (`game::option`, `frame()` hook, `m2run --opt N=V`).
- Arcade settings: Sonic keeps them like VF2 (backup RAM 0x3300, CRC-16 from the counter to 0x2e;
  GAME ASSIGNMENT 0x3340-0x335f with its CRC at 0x3302; the game name stored as 32-bit words
  reversed, "SONICTHEFIGHTER "; a RAM copy at 0x59c300). FREE PLAY is coin setting 26 (0x1b70:
  `cmpobne 26`), with bit 1 of 0x3320 clear. Checked: "FREE PLAY" on screen.
- Sonic the Fighters boots on the engine first time: warning, title, 3D attract mode, and random
  games play through stage 1 and 2 (`tools/m2_script.py`). The i960 natively and interpreted give
  identical frames logs (3000 frames). To check: shadows look jagged in some frames (compare with
  MAME).
- `m2dis` (was `lbdis`): `-s` sets where code may start (Sonic's boot is at 0xb0); `bx (g14)` counts
  as a leaf return (Sonic's compiler returns from `bal` that way).
- Tools: `tools/docker/Dockerfile` (sniper SDK + SDL3 + FreeType) used by
  `tools/release/container.sh`; `install.sh` reads `game.conf`/`art.conf` and grants the Flatpak
  Steam access to the game's folder (this PC's Steam is the Flatpak);
  `tools/art/sgdb-urls.sh` picks the SteamGridDB URLs with the API key (from
  `~/Projects/steamdeck.ports/local.conf`); `make_icon.py` draws letters on a faceted tile.
- Removed what only VF2 or other platforms used: netplay tests and fuzzers, Mac/Windows/Android
  tools.
- `tools/mame_snap.sh` takes `GAME` (the MAME set); give it absolute paths (it changes directory).
  Sonic against `mame sfight -nodrc` with the same inputs: frame 2000 identical (the jagged shadows
  are the game's own), but by frame 3100 the games have drifted apart (MAME has a K.O. ours doesn't
  yet): some timing differs between them. To look into (Last Bronx stayed identical).
- Packages: the build image (`localhost/m2-build:sniper`) builds; Sonic's Deck and Linux packages
  (8 MB) install with `install.sh --no-steam` here, download the 5 SteamGridDB images and run from
  the Steam Runtime build on Fedora (Vulkan, 57.4 fps). Not yet tried: adding to the Flatpak Steam
  (Steam must be closed) and a real Steam Deck.

- Releases: Sonic the Fighters v0.1.0, v0.1.1 (the round clock fix; the user confirmed it plays
  well); Fighting Vipers v0.1.0 (same day: boots first time; settings as VF2's, even its name; map
  1778 functions; Extras: Mahler, B.M. and a hidden Sonic model). Both pre-releases.

- The user asked for the secret characters as places of their own after the last fighter (one each,
  overlapping the row if needed) with a "?" portrait of ours, in the three games before DOA. Done:
  Sonic (Metal Sonic, Dr. Eggman, his robot after Knuckles), FV (Mahler, B.M., the hidden Sonic after
  Picky), Last Bronx in its own repo (Red Eye right of the last place). The engine got the means:
  `model2a::rom32/set_rom32/set_data8/rom_code_changed` (a game's tables moved and the code that reads
  them pointed there, the recompiler redoing what changed) and `src/game/portrait.h` (tiles and palette
  of our own in a char block the select leaves free, only while it's free or ours).

- FV v0.2.1: the user saw the select's widescreen sides repeating bits of the grid: the engine carried
  the tile layers to the sides of every wide frame. `game::info::wide_2d` lets a game say when (FV:
  fights only).
- Dead or Alive: `src/machine/prot0229.*` (MAME's 315-5838 compressor, 317-0229, and DOA's map at
  0x01d80000) passes the game's check first time. `game::info::erase_ff` (regions starting at 0xff:
  DOA's polygons). `arcade_settings::ram_coin`: DOA's test settings are in an EEPROM with its own sum,
  so free play writes the RAM copy's coin byte every frame instead. The game has Raidou's place
  built in (0x557a84 = 1). See ports.doa's worklog.

- `game::info::guard_name`: the controls page names the guard button as the game does ("Barrier
  (Guard)", the translated Guard in brackets; "Barrier + Punch"...). Sonic the Fighters. Checked with
  `VF2_MENU_KEYS` (menu keys by passes, a key every 6 from pass 30) and `VF2_SHOT_AT` (the window at
  those passes): `VF2_KEYS` goes by game frames, which stop while the menu is open.
- `tools/deck/sdp-package.sh deck|linux`: a game's package in steamdeck.ports' format WITH the
  player's ROM and the SteamGridDB images (as Last Bronx's local/ did), into steamdeck.ports' DEST
  (/run/media/pandi/tmp/<id>) for «Ports por red» or «Instalar <Juego>.desktop»; `--install` installs
  it on this PC with steamdeck.ports' instalar.sh. Own use only: it carries the ROM.

- **Monorepo** (the user's decision): `engine/` (src, third_party, assets, tools, engine.mk) and
  `games/<game>/`; the games' repositories brought in with their history (a subtree merge:
  `git fetch`, `merge -s ours`, `read-tree --prefix`; `git subtree` isn't installed), their `m2`
  submodules removed (`M2 = ../../engine`). Versions from per-game tags (`GAME_TAG` in the Makefile,
  `TAG` in dist/game.conf: `sonicfighters-v0.3.0` → v0.3.0). Sonic, FV and DOA give the same 12,006
  frames as before the move.
- **Last Bronx on the common engine** (`games/lastbronx`): its own copy of the engine dropped; its
  Extras ported to `src/extras.cpp` (Red Eye's six modes with his own place by default, the joke
  weapons) with two new hooks, `frame_after` (the cursor moved after the game reads the inputs) and
  `model2a::player_input`; the Saturn intro with its START TO SKIP in the game's letters
  (`intro_caption`); `wide_2d` as VF2's (the backdrop's scroll at tile word 0x5006). The select's "?"
  is drawn only for active players (+0 = 1) and only when char block 0x7f is ours
  (`m2portrait::draw` now says so): during a fight the CPU's block can stay in state 4 and the game
  uses that block. Its Extras' texts are English only now (they had 13 languages).
- Packages: `dist/extra/` is copied into the package as it is; `install.sh --intro` for games with
  `INTRO=1` in game.conf.

- **New default pad buttons** (the user's choice, mejoras.md): X punch, Y kick, A guard, B punch +
  guard, RB punch + kick, RT kick + guard, LB the three (`DEFAULT_PAD` in controls.h). settings.ini
  version 6: a player whose pad buttons are still the old defaults (`OLD_DEFAULT_PAD`, the Saturn's)
  gets the new ones, buttons changed by hand are kept. "Set up buttons" maps Guard/Punch/Kick to a/x/y
  and the leftover buttons to B RB RT LB. The packages' README.txt say so.
- **The Steam Deck's own controls last**: `open_pads` gives the "auto" players the free pads with
  the Deck's own (its name, or Valve's 28de:1205) last, so a pad plugged into a Deck is player 1's.
  Not tried on a Deck yet.

- **Display > 3D zoom** (the user's request, mejoras.md: the fighters small on a wide screen): Off,
  110-140% (`zoom_3d` in settings.ini). Only the 3D, and only the full-screen 3D window's polygons
  (the select's small windows aren't), only where the game has a stage (`wide_2d`'s say, or always
  without it). Applied in `model2_3d_project`, as each picture's polygons are projected: after the
  clipping and the polygon count the game reads (`polygon_count_r`), so the game runs the same with
  any zoom (online too). Each list takes it as it's set up (`raster_state::zoom`). Checked in Last
  Bronx and Fighting Vipers (the same timer at the same frame as without it). Texts: English and
  Spanish (the rest fall back to English).

- **settings.ini versioned, reset on a mismatch** (the user's decision): `VERSION` (7 now: 3D zoom,
  the new pad buttons) goes up whenever settings.ini's structure changes; a file of another version
  (or none said) isn't read, the defaults are used and written at once. Kept: online_name,
  roms_folder, the pad_mapping lines. The step-by-step upgrades (music 20 to 50, the GPU failures,
  the phone's fullscreen, the old pad buttons, Arcade mode's coin on View) are gone.

- **Display > HUD at the edges** (`hud_edges`, on by default; settings.ini version 8), from
  Daytona's recomp's idea (`docs/references.md`): in a wide fight (`wide_2d`), each piece of the
  HUD in `game::info::hud_zones` is taken out of the 2D layers over and under the 3D and put back
  `e` pixels out (`model2a::hud_to_edges`, after the layers are drawn, at the arcade's resolution).
  A bar is stretched: its outer end (`cap_out`) at the edge, its inner end (`cap_in`) where it was,
  the middle enlarged, so a bar half gone still shows half. The nearest source column of the same
  parity: the game's half-transparent checks (a bar's lost part) stay checks. Last Bronx's zones:
  the two bars, the names, the stage's name and the total time below; the timer and the WINs stay.
  Checked over a whole game (rounds, PERFECT, YOU LOSE, CONTINUE, GAME OVER, the title: untouched).

- **The game's flicker as half transparency** (`model2_video::flicker_steady`): Virtual-On's red
  banner ("GO AGAINST OTHER PLAYER!", 3D polygons) is drawn every other frame, which a CRT at 57 Hz
  showed see-through; here it flickered. Each frame's polygons get a key (their place on screen,
  rounded, their colours and texture); a polygon drawn, gone, drawn is blended at half, and the last
  frame's polygon drawn, gone, drawn, gone (four frames: one that moves never repeats its key, so no
  ghosts) is put in at its place in the list, blended. Blending at half: the CPU's fillmap has a third
  state (0x80: one blended in front; the one behind it mixed, then 0xff; nothing behind: premultiplied
  alpha 0x80 for the 2D under it, compose() and the GPU's premultiplied 3D texture); the GPU's kernels
  a second owner (`owner_b`, the first blended polygon) mixed in `shade`, `out` averaging the real
  alpha and `edge` putting a half one over the 2D. Shaders rebuilt with DXC 1.9 (`~/.local/opt/dxc`).
  The checks (`extra.checker`) were tried first: a visible grid at a high scale. Costs nothing
  measurable (Virtual-On's fight: run ~5.5 ms, draw ~3.4 at 2x, as without). `VF2_NO_FLICKER=1`: off.
- The window's title: the game's name (it said Virtua Fighter 2).

- **HUD at the edges for Sonic, Fighting Vipers and Dead or Alive** (their `hud_zones`, measured at 1x in
  a fight): the bars (Sonic's segments and zigzag frame repeat every 8 px: `hud_zone::period` 8, each
  column the nearest source column of the same phase; 2, the default, keeps the half-transparent checks),
  the ends' ornaments (Sonic's gold rings, Fighting Vipers' armour figures), the names, DOA's panels.
  `hud_to_edges` reads every piece from a copy of the layer and takes them all out first: Fighting
  Vipers' bar stretched over the armour figure's place was cut by the figure's piece taken out after it.

- **Display > Models** (the user's wish; `model_view`, settings.ini version 10): Normal, Wireframe
  (each polygon's edges as 0.6-pixel quads, solid, nothing filled), Untextured (the opaque textured
  polygons solid grey, lit by their own facing: their points back in the camera's space from the
  screen and 1/z, a fixed light; the game's luma is the same nearly everywhere in Last Bronx) and Unlit
  (every polygon at full luma: little change, the games light most things fully). `apply_view` at the
  end of `build_drawn`: the pictures only. The see-through textured polygons (hair, trees, signs) keep
  their textures in Untextured.

### Next

In [`pending.md`](../pending.md) (2026-12-02).

### Done before

- **Bug (Sonic v0.1.0, reported by the user): no round time, rounds over at once.** `settings_from`
  no longer checks VF2's name, so Sonic's settings block passed as VF2's and the host's first-boot
  defaults (`set_assignment`: version 2.1, 3 rounds in versus) wrote VF2's places: bit 6 of 0x3351 is
  Sonic's round time. m2run never runs that, so it didn't show there. Fixed: VF2's assignments only
  with `VF2_FEATURES`; `game::info::fix_backup` repairs a saved backup (Sonic: 0x3351 and 0x3341 back
  to 2, the block signed again). Lesson: test the game binary itself (`VF2_SCRIPT` + `VF2_QUIT_AFTER`
  with `shot` lines), not only m2run.

- **Model 2A board** (2026-12-02, for Dead or Alive's 2A sets): `game::program::model2a` puts the TGP
  (MB86234, `src/core/mb86233.*`, vf2-recomp's glue from before commit 1e35dc0) in the SHARC's place, with
  MAME's `copro_tgp_*` maps (the tables in `COPRO_TABLES`, the bank window onto buffer RAM and
  `copro_data`), 8-deep FIFOs that halt it (stall, HALT) and its reset on `copro_boot`; and the 2A's
  i960 map: texture RAM at 0x12000000/0x12400000 (16 bits a dword), luma RAM at 0x12800000 (umask32 0xff),
  the UART at 0x1c80000. A program version also carries its recompiler map and `coin_ram`.
  `romset::prefer`/`versions` and `alt_zips`: the version chosen in the menu, from the other sets beside.

- **Display > Stage: the training room** (2026-12-02, the user's wish, as Dead or Alive 6's tutorial; Last Bronx,
  Dead or Alive and Fighting Vipers: `game::info::training_room`; settings.ini `training_room`, version 11). In a
  fight's main window only the fighters are drawn, on a dark floor with a grid of ours; the 2D backdrop (maps 2 and 3)
  becomes a plain wall. Generic, no table per game (`model2_video::room_classify`), from each frame's objects (their
  matrix, focus, window and polygons: `raster_state::objs`, recorded only while it's on):
  - the stage: the objects drawn with the rotation (each axis made unit: Fighting Vipers draws its stage with and
    without a scale) that most pieces share, far apart (pieces x log2(2 + their extent): Last Bronx's one stage
    matrix, Dead or Alive's pieces each in its place with the world's turn; not a head and its hair, nor a ponytail's
    links);
  - the fighters: the other objects within 4 times their spread (by polygons) of their weighted middle, and that have
    moved in the stage's frame since first seen (`m_room_seen`: Fighting Vipers' fence and pole stay still). Shadows
    stay (their own flattened matrices), and the geometrizer's direct data (Last Bronx's trails);
  - the floor: the stage's up axis; its height the one most of the stage's polygons facing up are at (else the
    fighters' lowest point); squares of 1 world unit (the fighters are 1.3-1.7 tall); lines a tenth of a square
    wide (thinner, a low camera's far lines vanish), brighter every fifth, fading away from the fighters; clipped at a
    near plane and to 800 arcade pixels about the centre (the rasterizer drops a line that reaches far past the
    picture); the template polygon a fighter's (another window's viewport cut ours).
  No stage matrix or fighters found: the picture as the game draws it. Checked with m2run (`VF2_ROOM=1`,
  `VF2_ROOM_LOG=<frame>` lists the objects) in random fights of the three, and the game binary (DOA, GPU and CPU the
  same picture).
  - (2026-12-02) **Sonic the Fighters** too. The stage's props turned only about its up axis (`prop_of`: their up axis
    the stage's) are the stage's: drawn scaled as the stage (Sonic's ring ropes and posts, its lamp posts, at 1.29 or
    1.55; its fighters at 1), or four or more pieces with one matrix (Fighting Vipers' cage, moved when a wall breaks:
    it stayed). A stage chosen that is such props of another group (Fighting Vipers' cage seen from behind a wall, the
    stage's pieces all in one place) gives way to that group.
  - `game::info::in_fight`: the room only in a fight (Sonic: 0x500018 6 in a game, 8 in the demo's; Fighting Vipers:
    0x500018 6 or 0x500030 10). Their ranking and Sonic's story scenes have fighters on a stage too. 0x500030 changes
    between rounds: no good for this.
  - Not for Virtual-On (its mechs 16 units tall, dozens apart; the stage's obstacles stop shots, hiding them would
    show a fight that isn't the one played) nor Dynamite Cop (a beat 'em up through its levels). `VF2_OBA_LOG=file`: every 30th frame's objects (model address, count, place).


- **Dynamite Cop** (2026-12-02, the user's wish; `games/dynamitecop`): the first beat 'em up, on Model 2A or 2B.
  - **315-5881** (`src/machine/prot5881.*`, `game::info::prot_5881` its key): MAME's device as it is (its tables and
    decryption copied by script from `315-5881_crypt.cpp`), with `model2_5881_mem`'s map: RAM at 0x01d80000, the chip's
    16-bit ports at 0x01d90000 (`iomap_le`); its state saved in its own section (`sane()` checks its indices).
  - `eeprom_block` also takes AM1's block (`eeprom_layout::crc16`, `coin_add`, `free_at`, `copy_from`; Virtual-On's
    unchanged, checked with `--free-play`).
  - `game::info::guard_plain`: the third button's name alone (Dynamite Cop's Jump isn't a guard).
  - `random_fighter.cpp`: the bounds checks no longer wrap round (`a + n <= size` with `a` read from another game's
    program near 0xffffffff: Dynamite Cop's game binary crashed at start).

- **Icons from SteamGridDB** (2026-12-02, the user's wish): `engine/tools/art/fetch-icon.sh` puts the `icon` of
  `dist/art.conf` in `build/icon/icon.png` (a .ico made PNG, its largest image; under 256 enlarged to 256; not versioned,
  as the rest of SteamGridDB's art). `build.sh`, `container.sh` and `sdp-package.sh` run it; the package's `icon.png` and
  the window's icon (main.cpp: `../icon/icon.png` beside the binary) are it, ours (`assets/icon/icon.png`) if it can't
  be had. `install.sh` no longer downloads the icon (the package's). The URL can carry a crop, `#crop=x0,y0,x1,y1`:
  Fighting Vipers' only icon is 48x48, so its icon is Honey's face from its square cover (the user's choice).
- **Widescreen's sides** (2026-12-02, the user's report: tiles repeated on SEGA's logo and the titles), in `draw_2d`:
  - a screen of 2D alone (`polygons_shown() == 0`) isn't widened: its sides go by its edges (`fill_sides`: their
    commonest colour if it has 2 rows in 3 of the column, else black). Dead or Alive's EPA notice and title,
    Virtual-On's SEGA and title;
  - the 3D hidden at both edges by the 2D over it (19 rows in 20; Dead or Alive's title with its stage loading behind
    it) is a 4:3 screen too;
  - with 3D and no stage panorama, a side of the backdrop that's one colour at the edge (19 in 20) is that colour, the
    maps' parts over the 3D there taken out (Dynamite Cop's select: its tunnel is 3D, its portraits aren't repeated);
  - the framebuffer's screens (Last Bronx's SEGA, grey) get their sides as well (they were black).
  Checked on all six games from the boot to the select, at 16:9, on the GPU and the CPU. `fill_sides` takes the colour
  with 2 rows in 3 of the edge (it was 3 in 4: Virtual-On's SEGA as it slides in leaves 72% of the right edge white,
  that side was black for a second).

## 2026-12-03: the Steam Deck's first notes (deck.md)

- **Extras before the boot**: the games' options were set after the boot, so a setting the game reads only at boot
  (Dead or Alive's region) took a second start. Now before it; all six games boot and play with their defaults.
- **The window shown for the intro** (Last Bronx): it's made hidden and shown with the game's first picture, and the
  intro plays before that; `play_intro` shows it first. Checked on the Deck: the intro on screen.
- **Pads under Steam**: a game launched by Steam sees Steam Input's virtual pads (`Steam Virtual Gamepad`, 28de:11ff);
  SDL gives them the real pad's name and VID/PID from `SteamVirtualGamepadInfo` (Steam's file, slot by slot: on the
  Deck, slot 0 the Deck's controls, 28de:1205, slot 1 a HORIPAD, 0f0d:01ab), so "the Deck's controls last" holds.
  The log now says which pad each player has (`pads: P1 ... (vid:pid), P2 ...`) whenever it changes.
- Player 2's Start must start every game from the attract (the user's wish): checked in all six with two virtual
  pads. Fighting Vipers, Sonic, Last Bronx and Dynamite Cop already did; Dead or Alive (`start2_credit`) and Virtual-On
  (either pad plays) were fixed.
- Testing on the Deck over ssh (desktop mode): `steam steam://rungameid/<id>` (a shortcut's id: its appid << 32 |
  0x02000000, from `userdata/*/config/shortcuts.vdf`), a press written into Steam's virtual pad's evdev node
  (`/dev/input/eventN`, the one named "Microsoft X-Box 360 pad <slot>"), `spectacle -b -n -f -o` for the screen.
- **The other versions in the Deck package**: `sdp-package.sh` copied only `ZIP`. `ALT_ZIPS` in `dist/game.conf` (Dead
  or Alive: doab, doaa, doaab, doaae; Dynamite Cop: dyndeka2, dynamcopb, dyndeka2b) are copied too, those beside the
  ROM. Copied to the Deck by hand (md5 checked) and each version started there (`game_version`, the log's `the game:`).
