# CLAUDE.md

**ports.m2**: monorepo de los ports nativos de juegos de SEGA Model 2 a Linux y Steam Deck: el motor
común (`engine/`) y cada juego (`games/<juego>/`). Objetivo completo en [`objetivo.md`](objetivo.md).
Repo: git@github.com:jlcampana/ports.m2.git

Nace de Last Bronx (fork de vf2-recomp): mismo método (el i960 recompilado a código nativo, el resto
de la placa portado de MAME), mismo host (SDL3, menú RmlUi, mandos, pantalla ancha) y mismas builds
(contenedor del Steam Runtime). Su registro, `games/lastbronx/docs/worklog.md`, explica cómo se llegó
a cada pieza.

## Convenciones

- Idioma: documentación (README, `docs/`, README de los paquetes, mensajes de los scripts para el
  jugador) en **inglés**; comentarios del código, commits y al hablar con el usuario, en español.
- **Toda la memoria vive en este repo** (decisión del usuario, 2026-11-28): este `CLAUDE.md` y
  `docs/worklog.md` (lo común), `games/<juego>/docs/worklog.md` (lo de cada juego); no `~/.claude`.
- Nunca subir archivos de juego ni nada derivado: `build/`, `ref/`, `*.bin`, `*.zip`, `roms/` en
  `.gitignore`. Las imágenes de SteamGridDB tampoco: el instalador las descarga (`dist/art.conf`).
- `/tmp` es un tmpfs pequeño: compilar con `TMPDIR=$PWD/build/tmp` (los .s de m68000-sd*.cpp son
  enormes). `/home` va justo de espacio.
- **settings.ini lleva versión** (decisión del usuario, 2026-12-01): cada cambio de su estructura (una clave
  nueva, quitada o leída de otra forma, o un valor por defecto distinto) sube `VERSION` en
  `engine/src/host/main.cpp` (`settings::load`). Un fichero de otra versión no se lee: los ajustes vuelven a
  fábrica (se conservan `online_name`, `roms_folder` y los `pad_mapping`). Nada de mejoras paso a paso.
- Probar siempre también el binario del juego (`VF2_SCRIPT` + `VF2_QUIT_AFTER`; el menú con
  `VF2_MENU_KEYS` + `VF2_SHOT_AT`), no solo m2run: el fallo del tiempo de Sonic v0.1.0 solo salía ahí.

## Decisiones tomadas

- **Monorepo** (decisión del usuario, 2026-11-28): `engine/` y `games/<juego>/`, sin submódulos (cada
  juego compila con `M2 = ../../engine`); el historial de los repos de cada juego se conservó (fusión
  de subárbol). Releases con **tags por juego** (`sonicfighters-v0.3.0`; `GAME_TAG` en el Makefile,
  `TAG` en `dist/game.conf`). Los repos antiguos (ports.sonicfighters, ports.fvipers, ports.doa,
  ports.lastbronx) quedan archivados con un README que apunta aquí; sus releases siguen allí.
- **Motor común**: cada juego aporta su descriptor `game::info` (`engine/src/game/game.h`): ROMs, mapa
  del recompilador, ajustes del arcade, Extras (`options` + `frame`/`frame_after`), textos, icono,
  SteamGridDB. Ver `docs/engine.md`.
- **Secretos**: Extras los desbloquea; los personajes ocultos tienen **casilla propia en la selección**
  a continuación del último, con un retrato "?" nuestro si el juego no tiene (decisión del usuario).
- Last Bronx (de vf2-recomp): gráficos Vulkan vía SDL_GPU, licencia MIT (MAME conserva BSD-3; Keisho
  es GPLv3, solo como documentación), versión base Export (`lastbrnx` rev. A).
- Builds: Linux nativo (`engine/tools/linux/`), y paquetes Linux/Deck en el Steam Runtime 3 «sniper»
  con un **Dockerfile** (`engine/tools/docker/`). `install.sh` vale para la Deck y para Fedora (Steam
  nativo o Flatpak). Para instalar en la Deck como los ports de `~/Projects/losgatos.network/ports/steamdeck` (con la
  ROM, «Ports por red»): `engine/tools/deck/sdp-package.sh deck` (deja el paquete en su DEST,
  /run/media/pandi/tmp/<id>).

## Juegos

| Juego | Carpeta | Tags | SteamGridDB | ROM |
| --- | --- | --- | --- | --- |
| Sonic the Fighters | `games/sonicfighters` | `sonicfighters-v*` | 29859 | `sfight.zip` |
| Fighting Vipers | `games/fvipers` | `fvipers-v*` | 34896 | `fvipers.zip` (Rev. D) |
| Dead or Alive | `games/doa` | `doa-v*` | 37548 | `doa.zip` (2B Rev. C; también doab, doaa, doaab, doaae) |
| Last Bronx | `games/lastbronx` | `lastbronx-v*` | 5245248 | `lastbrnx.zip` |
| Virtual-On | `games/virtualon` | `virtualon-v*` | 38099 | `von.zip` (Export) |
| Dynamite Cop | `games/dynamitecop` | `dynamitecop-v*` | 37870 | `dynamcop.zip` (2A Export; también dyndeka2, dynamcopb, dyndeka2b) |

ROMs: `/run/media/pandi/Roms/isos.ports/model2/` (Last Bronx: `/run/media/pandi/Roms/isos.ports/lastbrox/`).
MAME 0.289 con sets completos en `/run/media/pandi/Roms/fullsets/mame/MAME 0.289 ROMs (non-merged)/`
(`engine/tools/mame_snap.sh`, `GAME=sfight`...). Referencias (no versionadas) en `ref/`: `ref/mame/`
(compresor 315-5838) y `ref/daytona-arcade-recomp` (recompilación del TGP, ver `docs/references.md`). Las de
`~/Projects/ports.lastbronx/ref/` (vf2-recomp, vf3-recomp, Keisho) se perdieron al borrar esa carpeta; el
driver de MAME se baja de GitHub (`src/mame/sega/model2*.cpp`).
- Ejecutar los juegos desde `games/<juego>` (`build/bin/<exe>`): no hay `build/` en la raíz del repo (había un
  binario viejo de antes del monorepo que daba los fallos ya arreglados).

## Estado y pendiente

**Al empezar cada sesión, leer [`pending.md`](pending.md)**: el estado (versiones publicadas, qué hay
instalado) y lo que queda por hacer. Se mantiene al día: lo hecho se quita de ahí y su historia va al worklog.

Las carpetas antiguas `~/Projects/ports.sonicfighters`, `ports.fightingvipers` y `ports.doa` son clones de
los repos archivados: ya no se trabaja en ellas (todo aquí). `ports.lastbronx` ya no existe. 
