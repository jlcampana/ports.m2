# CLAUDE.md

**ports.m2**: el motor común y las herramientas compartidas de los ports nativos de juegos de
SEGA Model 2 a Linux y Steam Deck. Objetivo completo en [`objetivo.md`](objetivo.md).
Repo: git@github.com:jlcampana/ports.m2.git

Nace de `~/Projects/ports.lastbronx` (Last Bronx, fork de vf2-recomp): mismo método (el i960
recompilado a código nativo, el resto de la placa portado de MAME), mismo host (SDL3, menú RmlUi,
mandos, pantalla ancha) y mismas builds (contenedor del Steam Runtime). Su `CLAUDE.md` y
`docs/lastbronx/worklog.md` (copiado aquí) explican cómo se llegó a cada pieza.

## Convenciones

- Idioma: documentación de los repos (README, `docs/`, README de los paquetes, mensajes de los
  scripts para el jugador) en **inglés**; comentarios del código, commits y al hablar con el
  usuario, en español.
- **Toda la memoria vive en este repo** (decisión del usuario, 2026-11-28): este `CLAUDE.md` y
  `docs/worklog.md`, no `~/.claude`. Los repos de cada juego tienen su propio `CLAUDE.md` y
  `docs/worklog.md` para lo que sea solo del juego.
- Nunca subir archivos de juego ni nada derivado: `build/`, `ref/`, `*.bin`, `*.zip`, `roms/` en
  `.gitignore`. Las imágenes de SteamGridDB tampoco: el instalador las descarga.
- `/tmp` es un tmpfs pequeño: compilar con `TMPDIR=$PWD/build/tmp` (los .s de m68000-sd*.cpp son
  enormes). `/home` va justo de espacio (~27 GB libres el 2026-11-28).

## Decisiones tomadas

- **Motor común** (decisión del usuario, 2026-11-28): ports.m2 tiene el motor Model 2 y las
  herramientas; cada juego lo incluye como **submódulo git** (`m2/`) y solo aporta lo suyo
  (descriptor `game::info`: ROMs, mapa del recompilador, ajustes del arcade, secretos, textos,
  icono, id de SteamGridDB). En desarrollo, `M2=../ports.m2`.
- **Secretos**: el menú Extras permite **desbloquear/activar** los secretos de cada juego (como
  Red Eye y las armas de broma de Last Bronx).
- **Orden**: primero Sonic the Fighters, luego Fighting Vipers y Dead or Alive.
- Los tres son **Model 2B CRX** (SHARC), como Last Bronx:
  - `sfight` (Sonic the Fighters, Japón) y `fvipers` (Rev. D): `model2b` normal (sin `geo_mesh`), con
    región `copro_data` (colisiones; el SHARC la lee en `0x1c00000`). MAME los marca
    MACHINE_NOT_WORKING: comprobar qué falla.
  - `doa` (Rev. C, 10-ene-1997) es `model2b_0229`: protección 317-0229 (compresor 315-5838 de
    MAME) en `0x01d80000`. Los `doaa/doaab/doaae` son Model 2A; `doapp` es de PlayStation (no vale).
- Builds como Last Bronx: Linux nativo (`tools/linux/`), y paquetes Linux/Deck en el Steam Runtime
  3 «sniper» con un **Dockerfile** (`tools/docker/`, como `~/Projects/steamdeck.ports`) que ya trae
  SDL3 y FreeType compilados. `install.sh` vale para la Deck y para Fedora (Steam nativo o
  Flatpak).

## Repos

| Juego | Directorio | GitHub | SteamGridDB | ROM |
| --- | --- | --- | --- | --- |
| Sonic the Fighters | `~/Projects/ports.sonicfighters` | jlcampana/ports.sonicfighters | 29859 | `sfight.zip` |
| Fighting Vipers | `~/Projects/ports.fightingvipers` | jlcampana/ports.fvipers | 34896 | `fvipers.zip` |
| Dead or Alive | `~/Projects/ports.doa` | jlcampana/ports.doa | 37548 | `doa.zip` |

ROMs: `/run/media/pandi/Roms/isos.ports/model2/`. Referencias (no versionadas) en
`~/Projects/ports.lastbronx/ref/` (vf2-recomp, vf3-recomp, Keisho, driver model2 de MAME).

## Estado (2026-11-28)

Los tres juegos funcionan y tienen release (pre-release, sin probar en una Deck real): Sonic the
Fighters v0.2.0, Fighting Vipers v0.2.1, Dead or Alive v0.1.0; Last Bronx (repo aparte) v0.1.4.
Secretos con casilla propia en la selección en los cuatro. Pendiente: ver `docs/worklog.md` (Next).
Probar siempre el binario del juego, no solo m2run (el fallo del tiempo de Sonic v0.1.0 solo salía ahí).

## Estructura

Ver `docs/worklog.md` (registro) y `docs/engine.md` (cómo se monta un juego sobre el motor).
