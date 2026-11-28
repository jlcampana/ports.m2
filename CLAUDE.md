# CLAUDE.md

Port nativo de **Sonic the Fighters** (SEGA AM2, 1996, Model 2B CRX, set de MAME `sfight`) a Linux y
Steam Deck, sobre el motor común **ports.m2** (submódulo `m2/`; en desarrollo `make M2=../ports.m2`).
La memoria compartida, las decisiones y las herramientas viven en `~/Projects/ports.m2` (su
`CLAUDE.md` y `docs/worklog.md`); aquí solo lo propio de Sonic (`docs/worklog.md`).

- Idioma: documentación del repo en inglés; código, commits y conversación en español.
- Nunca versionar ROMs ni nada derivado (`build/`, `*.bin`, `*.zip`, `roms/`).
- ROM: `/run/media/pandi/Roms/isos.ports/model2/sfight.zip`. Compilar con `TMPDIR=$PWD/build/tmp`.
- Repo: git@github.com:jlcampana/ports.sonicfighters.git. SteamGridDB 29859.
