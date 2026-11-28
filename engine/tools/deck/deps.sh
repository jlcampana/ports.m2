#!/usr/bin/env bash
# Instala lo necesario para compilar los paquetes de la Steam Deck y de Linux (tools/deck/build.sh,
# tools/linux/build.sh --release): podman (o docker, si ya lo tienes), curl, git y jq. El compilador,
# SDL3 y FreeType van en la imagen (tools/docker/Dockerfile, sobre el Steam Runtime 3 «sniper» de
# Valve, ~2 GB), que se construye aquí. Usa sudo para los paquetes.
set -euo pipefail
. /etc/os-release
ids=" ${ID:-} ${ID_LIKE:-} "
run() { echo "+ $*"; sudo "$@"; }
need=()
command -v podman >/dev/null || command -v docker >/dev/null || need+=(podman)
for c in curl git jq; do command -v $c >/dev/null || need+=($c); done
if ((${#need[@]})); then
	case "$ids" in
	*" fedora "*|*" rhel "*) run dnf install -y "${need[@]}" ;;
	*" debian "*|*" ubuntu "*) run apt-get update && run apt-get install -y "${need[@]}" ;;
	*" arch "*) run pacman -S --needed --noconfirm "${need[@]}" ;;
	*" suse "*|*" opensuse "*) run zypper install -y "${need[@]}" ;;
	*) echo "Install ${need[*]} with your distribution's package manager" >&2; exit 1 ;;
	esac
fi
M2=$(cd "$(dirname "$0")/../.." && pwd)
E=$(command -v podman || command -v docker)
SUM=$(sha256sum "$M2/tools/docker/Dockerfile" | cut -c1-16)
"$E" build --label m2.dockerfile="$SUM" -t localhost/m2-build:sniper "$M2/tools/docker"
echo "Done: ../../engine/tools/deck/build.sh"
