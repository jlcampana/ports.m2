# CLAUDE.md

Port nativo de **Fighting Vipers** (SEGA AM2, 1995, Model 2B CRX, set de MAME `fvipers`, Rev. D) a
Linux y Steam Deck, sobre el motor común **ports.m2** (submódulo `m2/`; en desarrollo
`make M2=../ports.m2`). La memoria compartida, las decisiones y las herramientas viven en
`~/Projects/ports.m2` (su `CLAUDE.md` y `docs/worklog.md`); aquí solo lo propio de FV
(`docs/worklog.md`).

- Idioma: documentación del repo en inglés; código, commits y conversación en español.
- Nunca versionar ROMs ni nada derivado (`build/`, `*.bin`, `*.zip`, `roms/`).
- ROM: `/run/media/pandi/Roms/isos.ports/model2/fvipers.zip`. Compilar con `TMPDIR=$PWD/build/tmp`.
- Repo: git@github.com:jlcampana/ports.fvipers.git. SteamGridDB 34896.
- Probar siempre también el binario del juego (`VF2_SCRIPT` + `VF2_QUIT_AFTER`), no solo m2run.
