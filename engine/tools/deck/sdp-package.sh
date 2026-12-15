#!/usr/bin/env bash
# Arma el paquete de un juego en el formato de ~/Projects/losgatos.network/ports/steamdeck (su tools/package.sh), CON la
# ROM del jugador y las imágenes de SteamGridDB, para instalarlo en la Steam Deck por red («Ports por
# red», el tools/serve.sh de steamdeck.ports) o con doble clic en «Instalar <Juego>.desktop», y en un PC
# con su instalar.sh. Como hizo Last Bronx con su local/. Lleva la ROM: es solo para uso propio, nunca se
# publica (el paquete público es el de las releases, sin ROM).
#
# Desde la carpeta del juego (games/<juego>):
#   ../../engine/tools/deck/sdp-package.sh deck|linux [--no-build] [--out carpeta] [--rom zip] [--install [base]] [--serve]
#     deck|linux  qué paquete (el de la Deck, Zen 2; o el de Linux genérico)
#     --no-build  usa el último compilado en build/release
#     --out       dónde dejarlo (por defecto: DEST de steamdeck.ports/local.conf, /run/media/pandi/tmp, + /<id>)
#     --rom       el zip de MAME (por defecto: $ROMS/<zip> o /run/media/pandi/Roms/isos.ports/model2/<zip>)
#                 (y los de ALT_ZIPS de dist/game.conf que estén junto a él: las otras versiones del juego)
#     --install   después, lo instala en este PC con el instalar.sh de steamdeck.ports (Steam cerrado)
#     --serve     después, arranca el servidor de steamdeck.ports (tools/serve.sh)
#
# Lo que conserva el instalador al reinstalar: settings.ini, backup1, eeprom, ranking_names.txt, Screenshots.
# Con INTRO=1 en dist/game.conf y assets/video/intro.mpg en la carpeta del juego, el paquete lleva la intro.
set -euo pipefail
M2=$(cd "$(dirname "$0")/../.." && pwd)
GAME=$(pwd)
[[ -f "$GAME/dist/game.conf" ]] || { echo "Run it from a game's folder, games/<game> (no dist/game.conf here)" >&2; exit 1; }
# NAME, DIR, EXE, ZIP...
# shellcheck source=/dev/null
. "$GAME/dist/game.conf"
SDP="${SDP:-$(cd "$M2/.." && pwd)/steamdeck}"   # (losgatos.network/ports/steamdeck, junto a ports/m2)
log() { printf '\e[1;34m[%s]\e[0m %s\n' "$EXE" "$*"; }
die() { printf '\e[1;31m[%s] %s\e[0m\n' "$EXE" "$*" >&2; exit 1; }

TARGET="${1:-}"; shift || true
[[ "$TARGET" == deck || "$TARGET" == linux ]] || die "deck or linux first (see --help)"
BUILD=1 OUT="" ROM="" INSTALL=0 BASE=() SERVE=0
while (($#)); do
	case "$1" in
	--no-build) BUILD=0; shift ;;
	--out) OUT="${2:?}"; shift 2 ;;
	--rom) ROM="${2:?}"; shift 2 ;;
	--install) INSTALL=1; shift; if [[ "${1:-}" != --* && -n "${1:-}" ]]; then BASE=("$1"); shift; fi ;;
	--serve) SERVE=1; shift ;;
	-h|--help) awk 'NR == 1 && /^#!/ { next } !/^#/ { exit } { sub(/^# ?/, ""); print }' "$0"; exit 0 ;;
	*) die "Unknown option: $1" ;;
	esac
done
command -v zstd >/dev/null || die "zstd is missing"
[[ -d "$SDP/tools/deck" ]] || die "steamdeck.ports not found at $SDP (SDP=...)"
ID="$EXE"
[[ -n "$ROM" ]] || ROM="${ROMS:-/run/media/pandi/Roms/isos.ports/model2}/$ZIP"
[[ -f "$ROM" ]] || die "No ROM: $ROM (--rom)"
if [[ -z "$OUT" ]]; then
	if ((INSTALL)) && [[ "$TARGET" == linux ]]; then OUT="$GAME/build/local/pc-package/$ID"
	else
		DEST="/run/media/pandi/tmp"
		# shellcheck source=/dev/null
		[[ -f "$SDP/local.conf" ]] && DEST="$(source "$SDP/local.conf"; echo "${DEST:-$DEST}")"
		[[ -d "$DEST" ]] || die "$DEST isn't mounted (--out)"
		OUT="$DEST/$ID"
	fi
fi
[[ "$TARGET" == deck ]] && SUFFIX=steamdeck || SUFFIX=linux-x86_64
if [[ -n "${TAG:-}" ]]; then VERSION="$(git describe --tags --always --dirty --match "$TAG-v*" 2>/dev/null | sed "s/^$TAG-//" || echo dev)"
else VERSION="$(git describe --tags --always --dirty 2>/dev/null || echo dev)"; fi

# 1. el juego, compilado en la imagen del Steam Runtime
if ((BUILD)); then
	log "Building ($TARGET, $VERSION)…"
	mkdir -p "$GAME/build"
	VERSION="$VERSION" "$M2/tools/release/container.sh" "$TARGET" >"$GAME/build/local-$TARGET.log" 2>&1 \
		|| die "The build failed: build/local-$TARGET.log"
fi
TARBALL="$(ls -t "$GAME"/build/release/"$DIR"-*-"$SUFFIX".tar.gz 2>/dev/null | head -1)"
[[ -n "$TARBALL" ]] || die "No $SUFFIX package in build/release (drop --no-build)"
((BUILD)) || VERSION="$(tar xzf "$TARBALL" -O "$DIR/VERSION")"

# 2. la carpeta del juego: el paquete + la ROM
STAGE="$GAME/build/local/$TARGET"
rm -rf "$STAGE" && mkdir -p "$STAGE"
tar xzf "$TARBALL" -C "$STAGE"
mv "$STAGE/$DIR" "$STAGE/$ID"
cp "$ROM" "$STAGE/$ID/roms/$ZIP"
# las otras versiones del juego (ALT_ZIPS de dist/game.conf: Menú > Arcade settings > Version), las que estén junto a la ROM
for z in ${ALT_ZIPS:-}; do
	if [[ -f "$(dirname "$ROM")/$z" ]]; then cp "$(dirname "$ROM")/$z" "$STAGE/$ID/roms/$z"; log "With $z"
	else log "No $z beside the ROM (that version left out)"; fi
done
# la intro del jugador (Last Bronx: su vídeo de Saturn, assets/video/intro.mpg; nunca en git)
if [[ "${INTRO:-0}" == 1 && -f "$GAME/assets/video/intro.mpg" ]]; then
	mkdir -p "$STAGE/$ID/assets/video" && cp "$GAME/assets/video/intro.mpg" "$STAGE/$ID/assets/video/"
fi
echo "$VERSION" >"$STAGE/$ID/.release-tag"

# 3. las imágenes (dist/art.conf; en caché)
CACHE="$GAME/build/local/art"
mkdir -p "$CACHE"
if [[ -f "$GAME/dist/art.conf" ]]; then
	while read -r kind url; do
		[[ -z "$kind" || "$kind" == \#* || "$kind" == icon ]] && continue   # (el icono, de fetch-icon.sh)
		[[ -s "$CACHE/$kind.png" ]] || curl -fsSL --max-time 60 -o "$CACHE/$kind.png" "$url" || log "Couldn't download the $kind"
	done <"$GAME/dist/art.conf"
	# (el icono ya en PNG: fetch-icon.sh pasa un .ico a PNG)
	(cd "$GAME" && "$M2/tools/art/fetch-icon.sh") && [[ -s "$GAME/build/icon/icon.png" ]] && cp "$GAME/build/icon/icon.png" "$CACHE/icon.png"
fi

# 4. el paquete, como tools/package.sh de steamdeck.ports
KEEP='settings.ini backup1 eeprom ranking_names.txt Screenshots'
EXEC="$DIR.sh"
mkdir -p "$OUT"
log "Compressing into $OUT/$ID.tar.zst…"
tar -C "$STAGE" -cf - "$ID" | zstd -T0 -6 -q -f -o "$OUT/$ID.tar.zst.part"
mv -f "$OUT/$ID.tar.zst.part" "$OUT/$ID.tar.zst"
(cd "$OUT" && sha256sum "$ID.tar.zst" >"$ID.tar.zst.sha256")
SIZE_KB="$(du -sk "$STAGE/$ID" | cut -f1)"
PC_GAMES=""
# shellcheck source=/dev/null
[[ -f "$SDP/local.conf" ]] && PC_GAMES="$(source "$SDP/local.conf"; echo "${PC_GAMES:-}")"
{
	echo "# Generated by ports.m2/engine/tools/deck/sdp-package.sh"
	printf 'ID=%q\nNAME=%q\nEXEC=%q\nPROTON=%q\nVERSION=%q\nSIZE_KB=%q\nPC_GAMES=%q\nKEEP=%q\nKEEP_EXCLUDE=%q\nPC_PROTON_DPI=%q\n' \
		"$ID" "$NAME" "$EXEC" 0 "$VERSION" "$SIZE_KB" "$PC_GAMES" "$KEEP" "" 192
} >"$OUT/game.conf"
install -m 755 "$SDP/tools/deck/instalar.sh" "$OUT/instalar.sh"
install -m 755 "$SDP/tools/deck/steam-art.py" "$OUT/steam-art.py"
install -m 755 "$SDP/tools/deck/proton-dpi.sh" "$OUT/proton-dpi.sh"
rm -rf "$OUT/art" && mkdir -p "$OUT/art"
cp "$CACHE"/*.png "$OUT/art/" 2>/dev/null || true
rm -f "$OUT"/Instalar*.desktop
{
	echo "[Desktop Entry]"
	echo "Type=Application"
	echo "Name=Instalar $NAME"
	echo "Comment=Instala $NAME ($VERSION) y lo añade a Steam"
	cat <<'EOF'
Exec=bash -c "exec \\"\\$(dirname \\"\\$1\\")/instalar.sh\\"" instalar %k
EOF
	echo "Icon=system-software-install"
	echo "Terminal=true"
} >"$OUT/Instalar $NAME.desktop"
chmod +x "$OUT/Instalar $NAME.desktop"
cat >"$OUT/README.md" <<EOF
# $NAME ($VERSION)

$NAME Recomp (ports.m2), paquete $SUFFIX con la ROM y las imágenes de SteamGridDB. Hecho con
ports.m2/engine/tools/deck/sdp-package.sh: solo para uso propio (lleva la ROM).

- En la Deck: «Ports por red» (tools/serve.sh de steamdeck.ports) o doble clic en
  «Instalar $NAME.desktop».
- Se instala en <base>/$ID; al reinstalar conserva: $KEEP.
- Ocupa $((SIZE_KB / 1024)) MB instalado. Ejecutable: $EXEC (Linux nativo, sin Proton).
EOF
log "Done: $OUT ($(du -sh "$OUT/$ID.tar.zst" | cut -f1), $VERSION)"

if ((INSTALL)); then exec "$OUT/instalar.sh" ${BASE[@]+"${BASE[@]}"}; fi
if ((SERVE)); then exec "$SDP/tools/serve.sh"; fi
log "In the Deck: «Ports por red» (restart $SDP/tools/serve.sh if it was running), or copy the folder and double-click «Instalar $NAME.desktop»"
