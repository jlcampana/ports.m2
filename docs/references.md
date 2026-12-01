# References

Other projects and sources this engine draws on or may draw on. Clones go in `ref/` (not versioned).

## MAME

- `src/mame/sega/model2.cpp`, `model2_v.cpp`: the Model 2 driver the board is ported from (BSD-3).
  The geometrizer's environment map commands (1A-1C, `m_geo_mesh`, Last Bronx) came from it on
  2026-12-01.
- MAME 0.289 with full sets is the oracle: `engine/tools/mame_snap.sh` (`GAME=<set>`).

## Daytona USA static recompilation

<https://github.com/baliebox4916/daytona-arcade-recomp> (BSD-3, Ben Templeman and contributors).
Clone: `ref/daytona-arcade-recomp` (at `de1fc57`, 2026-11-05).

Daytona USA on the original Model 2 board: the i960 program and the program the game uploads to
the TGP statically recompiled to C++; geometrizer, rasterizer and tilemaps native; MAME only as a
test oracle. Desktop, Android, iOS, PS Vita and Dreamcast builds.

What matters to us:

- **The TGP recompiler** (`tools/m2tgprecomp`, `src/runtime/tgp.h`, `tgp.cpp`, `m2_tgp_board.*`;
  `docs/daytona-usa-recomp-design.md`, "Geometry (TGP) and rendering"). The TGP (MB86234, MAME's
  MB86233 core) has no microcode ROM: the i960 uploads its program (`coproctl` bit 31 routes FIFO
  writes into its 4K-word program RAM). The tool turns that program into C++: one label per word,
  MAME's semantics inlined per instruction, direct gotos for constant branches, a switch for
  computed ones, a hard error on a word that isn't an instruction. The TGP runs only when the i960
  reads its output FIFO or status, until it stalls on an empty input FIFO (no cycle model).
  Checked against MAME bit for bit (230 M instructions in a race). `tgp.cpp` has the board's table
  ports (sin/cos, atan, 1/x, 1/sqrt) and the banked window onto buffer RAM.
  **Not used here**: our games are Model 2B (a SHARC). It's the way to go for a Model 2 or 2A game
  (Daytona, VF2, Dead or Alive's 2A sets). The same idea for the SHARC's uploaded program would
  replace our interpreter, if it ever costs too much on a Steam Deck.
- **Widescreen** (design doc, "Enhancements"): the same focal length with the viewport widened, as
  ours. Their "HUD at the screen edges" moves the race HUD's side groups out by the margin (blobs of
  the front layer's pixels, moved only when wholly inside a group). For our fighting games the
  energy bars would need stretching too (their ends kept, their middle stretched), not only moving.
  Their "Stretch tile background" stretches the sky picture across a wide frame (ours mirrors it:
  `game::info::wide_mirror`).
- Draw distance and polygon budget: hooks into Daytona's own scenery selection; game-specific.
- Texture filtering, MSAA, a higher frame rate by interpolation: plans there; we have the board's
  bilinear texel fetch, antialiasing and smooth motion.
