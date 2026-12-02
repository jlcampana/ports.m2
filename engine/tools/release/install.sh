#!/usr/bin/env bash
# Installs the game and adds it to Steam with its artwork (Steam Deck or any Linux PC: Steam
# installed natively or as a Flatpak). It comes in the package (<Game>/install.sh). From a
# terminal or by double-clicking:
#
#   ./install.sh [options]
#     --rom <set.zip>         copy your MAME set to roms/
#     --intro <video or url>  (games with an intro video, Last Bronx) convert it with convert-intro.sh (ffmpeg)
#     --dest <folder>         where to install (default ~/Games/<Game>; on the Deck it asks if
#                             there's an SD card)
#     --no-steam              don't add it to Steam
#     --no-art                don't download the SteamGridDB artwork
#     -h, --help              this help
#
# 1. Copies the game to the destination folder. If it was already there, it updates it: your
#    settings, ROM and screenshots are kept.
# 2. Adds it to Steam as a non-Steam game (native Linux, no Proton): on the Deck with Steam open,
#    with steamos-add-to-steam; otherwise by writing shortcuts.vdf with Steam closed. On a PC it
#    also adds it to the applications menu.
# 3. Downloads from SteamGridDB the cover, header, hero, logo and icon (art.conf: their URLs) and
#    sets them on the game's Steam page.
# (ports.m2: tools/release/install.sh; the game's details are in game.conf)
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# NAME, DIR, EXE, ZIP, ZIP_MATCH, COMMENT (game.conf, del repo del juego)
# shellcheck source=/dev/null
. "$HERE/game.conf"
EXEC="$DIR.sh"
# Las imágenes de la ficha (art.conf: tipo y URL del CDN de SteamGridDB)
ART=()
[[ -f "$HERE/art.conf" ]] && while read -r kind url; do
	[[ -z "$kind" || "$kind" == \#* ]] || ART+=("$kind $url")
done <"$HERE/art.conf"

say()  { printf '\e[1;34m==>\e[0m %s\n' "$*"; }
warn() { printf '\e[1;33m[warning]\e[0m %s\n' "$*"; }
pause() { [[ -t 0 && "${INSTALL_NO_PAUSE:-0}" != 1 ]] && read -rp "Press Enter to close…" _ || true; }
fail() { printf '\e[1;31m[error]\e[0m %s\n' "$*" >&2; pause; exit 1; }

ROM="" INTRO_SRC="" DEST="" STEAM=1 GET_ART=1
while (($#)); do
	case "$1" in
	--rom) ROM="${2:?--rom <$ZIP>}"; shift 2 ;;
	--intro) INTRO_SRC="${2:?--intro <video or url>}"; shift 2 ;;
	--dest) DEST="${2:?--dest <folder>}"; shift 2 ;;
	--no-steam) STEAM=0; shift ;;
	--no-art) GET_ART=0; shift ;;
	-h|--help) awk 'NR == 1 && /^#!/ { next } !/^#/ { exit } { sub(/^# ?/, ""); print }' "$0"; exit 0 ;;
	*) fail "Unknown option: $1 (see --help)" ;;
	esac
done
[[ -z "$ROM" ]] || { [[ -f "$ROM" ]] || fail "Can't find $ROM"; ROM="$(realpath "$ROM")"; }
[[ -z "$INTRO_SRC" || "$INTRO_SRC" == http* ]] || { [[ -f "$INTRO_SRC" ]] || fail "Can't find $INTRO_SRC"; INTRO_SRC="$(realpath "$INTRO_SRC")"; }

ON_DECK=0
if grep -qi '^ID=steamos' /etc/os-release 2>/dev/null || command -v steamos-add-to-steam >/dev/null; then ON_DECK=1; fi
say "$NAME installer ($(cat "$HERE/VERSION" 2>/dev/null || echo '?'))"

# --- 1. Copiar ---------------------------------------------------------------
if [[ -z "$DEST" ]]; then
	options=("$HOME/Games")
	if ((ON_DECK)); then
		while IFS= read -r mnt; do
			[[ -w "$mnt" && "$HERE" != "$mnt"* ]] && options+=("$mnt/Games")
		done < <(findmnt -rn -o TARGET 2>/dev/null | grep '^/run/media/' || true)
	fi
	if ((${#options[@]} > 1)) && [[ -t 0 ]]; then
		echo "Where should it be installed?"
		for i in "${!options[@]}"; do printf '  %d) %s/%s\n' "$((i + 1))" "${options[$i]}" "$DIR"; done
		read -rp "Option [1]: " n
		n="${n:-1}"
		[[ "$n" =~ ^[0-9]+$ ]] && ((n >= 1 && n <= ${#options[@]})) || fail "Not a valid option"
		DEST="${options[$((n - 1))]}/$DIR"
	else
		DEST="${options[0]}/$DIR"
	fi
fi
mkdir -p "$DEST"
DEST="$(cd "$DEST" && pwd)"
if [[ "$DEST" != "$HERE" ]]; then
	[[ -f "$DEST/$EXE" ]] && say "Updating the installation in $DEST (your settings and ROM are kept)" \
		|| say "Installing to $DEST"
	# el paquete por encima: lo del jugador (settings.ini, roms/<zip>…) no está en él
	(cd "$HERE" && tar cf - --exclude="./roms/$ZIP" --exclude=./assets/video/intro.mpg .) | (cd "$DEST" && tar xf -)
	# sin la ROM (o la intro) en destino, la del paquete si se puso ahí
	if [[ -f "$HERE/roms/$ZIP" && ! -f "$DEST/roms/$ZIP" ]]; then cp "$HERE/roms/$ZIP" "$DEST/roms/"; fi
	if [[ -f "$HERE/assets/video/intro.mpg" && ! -f "$DEST/assets/video/intro.mpg" ]]; then mkdir -p "$DEST/assets/video"; cp "$HERE/assets/video/intro.mpg" "$DEST/assets/video/"; fi
else
	say "Staying in $DEST"
fi
mkdir -p "$DEST/roms"
chmod +x "$DEST/$EXE" "$DEST/$EXEC"

if [[ -n "$ROM" ]]; then
	if command -v unzip >/dev/null && ! unzip -l "$ROM" 2>/dev/null | grep -qiE "$ZIP_MATCH"; then
		warn "$ROM doesn't look like the MAME set ($ZIP); copying it anyway"
	fi
	cp "$ROM" "$DEST/roms/$ZIP" && say "ROM copied to $DEST/roms/$ZIP"
fi
[[ -f "$DEST/roms/$ZIP" ]] || warn "No ROM yet: put your $ZIP (MAME set) in $DEST/roms/ (or pick it when the game starts)"
if [[ "${INTRO:-0}" == 1 ]]; then
	mkdir -p "$DEST/assets/video"
	if [[ -n "$INTRO_SRC" ]]; then "$DEST/convert-intro.sh" "$INTRO_SRC" "$DEST/assets/video/intro.mpg" || warn "Couldn't convert the intro"; fi
	[[ -f "$DEST/assets/video/intro.mpg" ]] || echo "    (Optional) the intro video: ./install.sh --intro <video.mp4 or url>; see README.txt"
fi

# --- 2. Steam y menú ---------------------------------------------------------
quote() {   # para Exec= de un .desktop
	local s="${1//\\/\\\\}"
	s="${s//\"/\\\"}"; s="${s//\`/\\\`}"; s="${s//\$/\\\$}"; s="${s//%/%%}"
	printf '"%s"' "$s"
}
ARTDIR="$DEST/.steam-art"
ICON="$DEST/icon.png"
if ((GET_ART)); then
	mkdir -p "$ARTDIR"
	for a in ${ART[@]+"${ART[@]}"}; do
		read -r kind url <<<"$a"
		[[ "$kind" == icon ]] && continue   # (el icono va en el paquete, icon.png, ya en PNG: fetch-icon.sh)
		f="$ARTDIR/$kind.${url##*.}"
		[[ -s "$f" ]] || curl -fsSL --max-time 60 -o "$f" "$url" || { rm -f "$f"; warn "Couldn't download the $kind from SteamGridDB"; }
	done
fi
DESKTOP="$DEST/$EXE.desktop"
cat >"$DESKTOP" <<EOF
[Desktop Entry]
Type=Application
Name=$NAME
Comment=$COMMENT
Exec=$(quote "$DEST/$EXEC")
Path=$DEST
Icon=$ICON
Terminal=false
Categories=Game;
EOF
chmod +x "$DESKTOP"
if ((!ON_DECK)); then
	apps="${XDG_DATA_HOME:-$HOME/.local/share}/applications"
	mkdir -p "$apps" && cp "$DESKTOP" "$apps/$EXE-recomp.desktop" && say "Added to the applications menu"
fi

ARTPY=(python3 -I "$DEST/steam-art.py")
# Steam de Flatpak (Fedora y otras): solo ve las carpetas que se le dan; sin esto no arranca el juego
if ((STEAM && !ON_DECK)) && command -v flatpak >/dev/null && flatpak info com.valvesoftware.Steam >/dev/null 2>&1; then
	flatpak override --user --filesystem="$DEST" com.valvesoftware.Steam \
		&& say "Steam (Flatpak) can now see $DEST" || warn "Couldn't give Steam (Flatpak) access to $DEST: flatpak override --user --filesystem=\"$DEST\" com.valvesoftware.Steam"
fi
if ((STEAM)); then
	if "${ARTPY[@]}" find "$DEST" >/dev/null 2>&1; then
		say "Already in Steam: not added again"
	elif ((ON_DECK)) && pgrep -x steam >/dev/null; then
		say "Adding it to Steam…"
		steamos-add-to-steam "$DESKTOP" || warn "steamos-add-to-steam failed"
		for _ in $(seq 20); do "${ARTPY[@]}" find "$DEST" >/dev/null 2>&1 && break; sleep 1; done
	else
		# shortcuts.vdf a mano: Steam lo reescribe al salir, así que tiene que estar cerrado
		while pgrep -x steam >/dev/null; do
			warn "Steam is open. To add the game it has to be closed (Steam → Exit)."
			read -rp "Close it and press Enter (or type \"n\" not to add it to Steam): " a || a=n
			[[ "$a" =~ ^[nN] ]] && break
		done
		if pgrep -x steam >/dev/null; then
			warn "Not added to Steam; run ./install.sh again with Steam closed"
			STEAM=0
		elif "${ARTPY[@]}" add "$DEST/$EXEC" "$NAME" --icon "$ICON" >/dev/null; then
			say "Added \"$NAME\" to Steam"
		else
			warn "Couldn't add it to Steam (is it installed?)"
			STEAM=0
		fi
	fi
	# --- 3. Imágenes ---------------------------------------------------------
	if ((STEAM && GET_ART)) && [[ -d "$ARTDIR" ]]; then
		"${ARTPY[@]}" art "$DEST" "$ARTDIR" && say "Artwork set on the game's Steam page" \
			|| warn "Couldn't set the artwork; try ./install.sh again"
	fi
fi

echo
say "Installed: $DEST"
echo "    To play: Steam (or the applications menu), or $DEST/$EXEC"
echo "    If Steam was already open and you don't see the artwork, restart it."
pause
