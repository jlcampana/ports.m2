# CLAUDE.md

Port nativo de **Dead or Alive** (Tecmo, 1996; set de MAME `doa`, Model 2B CRX Rev. C con la
protección 317-0229) a Linux y Steam Deck, sobre el motor común **ports.m2** (submódulo `m2/`; en
desarrollo `make M2=../ports.m2`). La memoria compartida, las decisiones y las herramientas viven en
`~/Projects/ports.m2` (su `CLAUDE.md` y `docs/worklog.md`); aquí solo lo propio de DOA
(`docs/worklog.md`).

- Idioma: documentación del repo en inglés; código, commits y conversación en español.
- Nunca versionar ROMs ni nada derivado (`build/`, `*.bin`, `*.zip`, `roms/`).
- ROM: `/run/media/pandi/Roms/isos.ports/model2/doa.zip`. Compilar con `TMPDIR=$PWD/build/tmp`.
- Repo: git@github.com:jlcampana/ports.doa.git. SteamGridDB 37548.
- Probar siempre también el binario del juego (`VF2_SCRIPT` + `VF2_QUIT_AFTER`), no solo m2run.
