#!/usr/bin/env bash
# Compila el juego para este Linux, con las bibliotecas del sistema (tools/linux/deps.sh). Desde el
# repo del juego:
#   ../../engine/tools/linux/build.sh            build/bin/<juego> y las herramientas (m2run, m2dis...)
#   ../../engine/tools/linux/build.sh --release  el paquete para cualquier Linux x86-64, compilado en la imagen
#                                      del Steam Runtime (como el de la Deck; podman o docker:
#                                      ../../engine/tools/deck/deps.sh): build/release/<Juego>-<v>-linux-x86_64.tar.gz
set -euo pipefail
M2=$(cd "$(dirname "$0")/../.." && pwd)
if [[ "${1:-}" == --release ]]; then exec "$M2/tools/release/container.sh" linux; fi
command -v pkg-config >/dev/null && pkg-config --exists sdl3 freetype2 zlib \
	|| { echo "Missing dependencies: $M2/tools/linux/deps.sh" >&2; exit 1; }
CXX=${CXX:-$(command -v clang++ >/dev/null && echo clang++ || echo g++)}
mkdir -p build/tmp
"$M2/tools/art/fetch-icon.sh"   # (el icono de SteamGridDB para la ventana: build/icon/icon.png)
TMPDIR=$PWD/build/tmp make -j"$(nproc)" M2="$M2" CXX="$CXX" "$@"
