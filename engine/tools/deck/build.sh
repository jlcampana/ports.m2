#!/usr/bin/env bash
# El paquete para la Steam Deck, compilado en la imagen del Steam Runtime 3 «sniper» (tools/docker/
# Dockerfile; podman o docker: deps.sh) y optimizado para su CPU (Zen 2). Desde la carpeta del juego (games/<juego>):
#   ../../engine/tools/deck/build.sh   -> build/release/<Juego>-<versión>-steamdeck.tar.gz
# Dentro, <Juego>/install.sh lo instala en la Deck y lo añade a Steam con sus imágenes.
set -euo pipefail
exec "$(dirname "$0")/../release/container.sh" deck
