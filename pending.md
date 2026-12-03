# Pending

What's left to do across the monorepo (2026-12-02). Read this at the start of every session; take items
off as they're done (their story goes to `docs/worklog.md` or the game's own worklog).

## State

All six games have a pre-release on the same engine (commit bace49e, 2026-12-03): sonicfighters-v0.6.1,
fvipers-v0.5.2, virtualon-v0.2.2, doa-v0.4.2, lastbronx-v0.4.2, dynamitecop-v0.1.2. On the Deck: these builds (by ssh). They're installed
in this PC's Steam (`~/Games/<DIR>`), and their Deck packages ("Ports por red") are in
`/run/media/pandi/tmp/<id>`.

## To do

1. **The user's Xbox pad** (Microsoft Controller, 045e:0b4e): SDL takes it with a generic mapping and its
   sticks read -32768 at rest. Check with the user that Start works and the sticks aren't held at rest in
   the games. `engine/tools/padtest.c` lists the pads SDL sees (with their mapping) and prints the first
   one's buttons and axes (build line at its top).
2. **Sonic the Fighters: the drift against MAME.** It drifts from MAME over time; not looked into yet.
3. **A real Steam Deck.** First notes in `deck.md` (2026-12-03): Dead or Alive's Start, Last Bronx's intro and
   Virtual-On's second pad are fixed and installed on the Deck (not released yet). Left: in Game Mode with the HORIPAD
   on, check each game's log line `pads:` (the HORI should be P1: the user saw it as P2 in Game Mode; in desktop mode
   it's P1) and Fighting Vipers (no notes yet).
4. **Virtual-On's versus.** The arcade's versus is two linked boards ("Twin"); later, maybe through
   online play.

5. **Last Bronx's earlier releases carry the Saturn intro** (`assets/video/intro.mpg`, 190 MB: the packaging copied the
   game's local `assets/` whole; fixed in `inside.sh` for v0.4.2): v0.2.0, v0.3.0, v0.4.0, v0.4.1 here. Their assets
   should be deleted (the user's call).

## Known, small

- Fighting Vipers, training room: a faint red pole in some frames (m2run, frame 4100 of the attract).
- Sonic the Fighters: the fighters' long shadows are the game's own, not ours.
- No training room for Virtual-On (the stage's obstacles stop shots: hiding them shows a fight that isn't
  the one played) nor Dynamite Cop (a beat 'em up through its levels). On purpose.
