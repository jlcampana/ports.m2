#!/usr/bin/env bash
# Para el desarrollador: elige en SteamGridDB las imágenes de la ficha de Steam de un juego (las más
# votadas de cada tipo) y escribe sus URLs del CDN en un art.conf, que va al repo del juego y al
# paquete. Las imágenes no se versionan: install.sh las descarga de esas URLs al instalar (sin clave).
#
#   tools/art/sgdb-urls.sh <id de SteamGridDB> > art.conf
#
# Necesita una API key de SteamGridDB (gratis: https://www.steamgriddb.com/profile/preferences/api)
# en STEAMGRIDDB_API_KEY, o en ~/Projects/losgatos.network/ports/steamdeck/local.conf. Y curl y jq.
set -euo pipefail
GAME=${1:?SteamGridDB game id}
SDP_CONF="$(cd "$(dirname "$0")/../../../.." && pwd)/steamdeck/local.conf"   # ports/steamdeck, junto a ports/m2
if [[ -z "${STEAMGRIDDB_API_KEY:-}" && -f "$SDP_CONF" ]]; then
	STEAMGRIDDB_API_KEY=$(. "$SDP_CONF" && echo "${STEAMGRIDDB_API_KEY:-}")
fi
[[ -n "${STEAMGRIDDB_API_KEY:-}" ]] || { echo "STEAMGRIDDB_API_KEY is missing" >&2; exit 1; }
command -v jq >/dev/null || { echo "jq is missing" >&2; exit 1; }
api() { curl -fsS -H "Authorization: Bearer $STEAMGRIDDB_API_KEY" "https://www.steamgriddb.com/api/v2/$1"; }
# la más votada (la API ya las da ordenadas por puntuación); ART_<TIPO> fija una en concreto (id de la imagen)
pick() {   # tipo endpoint consulta
	local kind=$1 ep=$2 q=$3 fixed var url
	var="ART_${kind^^}"; fixed=${!var:-}
	if [[ -n "$fixed" ]]; then
		url=$(api "$ep/game/$GAME?$q" | jq -r --arg id "$fixed" '.data[] | select((.id|tostring) == $id) | .url' | head -1)
	else
		url=$(api "$ep/game/$GAME?$q" | jq -r '.data | sort_by(-(.score // 0)) | .[0].url // empty')
	fi
	[[ -n "$url" ]] && printf '%-6s %s\n' "$kind" "$url" || echo "no $kind for game $GAME" >&2
}
echo "# SteamGridDB https://www.steamgriddb.com/game/$GAME (tools/art/sgdb-urls.sh): type and CDN url"
pick cover grids "dimensions=600x900&types=static&nsfw=false&humor=false"
pick header grids "dimensions=920x430,460x215&types=static&nsfw=false&humor=false"
pick hero heroes "types=static&nsfw=false&humor=false"
pick logo logos "types=static&nsfw=false&humor=false"
pick icon icons "types=static&nsfw=false&humor=false"
