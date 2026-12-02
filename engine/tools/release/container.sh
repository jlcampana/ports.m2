#!/usr/bin/env bash
# Compila el paquete de un juego dentro de la imagen del Steam Runtime 3 «sniper» (tools/docker/
# Dockerfile: la construye la primera vez): el programa se enlaza contra las bibliotecas que trae
# cualquier Steam (glibc 2.31), así que vale para la Steam Deck y para casi cualquier Linux x86-64.
# Se ejecuta desde la carpeta del juego (games/<juego>):
#
#   ../../engine/tools/release/container.sh linux|deck
#     linux  build/release/<DIR>-<versión>-linux-x86_64.tar.gz   (x86-64 genérico, -O2)
#     deck   build/release/<DIR>-<versión>-steamdeck.tar.gz      (-O3 para la CPU de la Deck,
#            Zen 2: x86-64-v3, sin FMA para dar los mismos resultados que el genérico)
#
# Necesita podman o docker (../../engine/tools/deck/deps.sh). VERSION=v0.1.0 fija la versión (por defecto, la
# de git describe del juego). El paquete no lleva nada de la ROM.
set -euo pipefail
TARGET=${1:?linux or deck}
[[ "$TARGET" == linux || "$TARGET" == deck ]] || { echo "target: linux or deck" >&2; exit 1; }
M2=$(cd "$(dirname "$0")/../.." && pwd)
GAME=$(pwd)
[[ -f "$GAME/dist/game.conf" ]] || { echo "Run it from a game's folder, games/<game> (no dist/game.conf here)" >&2; exit 1; }
IMG=localhost/m2-build:sniper

if command -v podman >/dev/null; then ENGINE=podman; RUN=(podman run --security-opt label=disable --userns=keep-id)
elif command -v docker >/dev/null; then ENGINE=docker; RUN=(docker run --user "$(id -u):$(id -g)")
else echo "podman or docker is missing: ../../engine/tools/deck/deps.sh" >&2; exit 1; fi
# la imagen: se reconstruye si cambia el Dockerfile (su hash en una etiqueta)
SUM=$(sha256sum "$M2/tools/docker/Dockerfile" | cut -c1-16)
if [[ "$($ENGINE image inspect --format '{{ index .Config.Labels "m2.dockerfile" }}' "$IMG" 2>/dev/null)" != "$SUM" ]]; then
	echo "Building the image $IMG (Steam Runtime sniper + SDL3 + FreeType; once)…"
	$ENGINE build --label m2.dockerfile="$SUM" -t "$IMG" "$M2/tools/docker"
fi

# el icono de SteamGridDB (build/icon/icon.png; sin él, el nuestro)
"$M2/tools/art/fetch-icon.sh"
# LICENSES.txt (las fuentes de SDL3, FreeType y zlib para sus licencias)
"$M2/tools/release/licenses.sh" "$GAME/build/release/LICENSES.txt"
# (monorepo: los tags del juego llevan su prefijo, TAG de dist/game.conf: sonicfighters-v0.3.0)
TAG=$(. "$GAME/dist/game.conf"; echo "${TAG:-}")
if [[ -n "$TAG" ]]; then VERSION=${VERSION:-$(git describe --tags --always --match "$TAG-v*" 2>/dev/null | sed "s/^$TAG-//" || echo dev)}
else VERSION=${VERSION:-$(git describe --tags --always 2>/dev/null || echo dev)}; fi
DATE=$(git log -1 --format=%cd --date=format:'%b %-d %Y' 2>/dev/null || true)
COMMIT=$(git rev-parse --short HEAD 2>/dev/null || true)
# el motor (engine/) fuera de la carpeta del juego: montado aparte, en /m2
case "$M2/" in "$GAME"/*) M2IN=/src/${M2#"$GAME"/}; MOUNT=() ;; *) M2IN=/m2; MOUNT=(-v "$M2":/m2) ;; esac
"${RUN[@]}" --rm --platform linux/amd64 -e TARGET="$TARGET" -e VF2_VERSION="$VERSION" -e VF2_DATE="$DATE" \
	-e VF2_COMMIT="$COMMIT" -e M2="$M2IN" -v "$GAME":/src "${MOUNT[@]}" -w /src "$IMG" bash "$M2IN/tools/release/inside.sh"
