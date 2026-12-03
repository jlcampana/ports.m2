#!/bin/bash
# Se ejecuta dentro de la imagen m2-build (ver container.sh), en el repo del juego: compila el juego
# y arma el paquete de TARGET (linux o deck) con lo de dist/ (game.conf, art.conf, README.txt).
set -euo pipefail
. dist/game.conf   # NAME, DIR, EXE, ZIP...
D=build/release
mkdir -p $D
export HOME=/tmp   # (podman con --userns=keep-id: el usuario no tiene casa dentro)
DEPS=${M2_DEPS:-/opt/m2deps}

WARN="-Wall -Wno-unused-variable -Wno-unused-but-set-variable -Wno-unused-function"
if [ "$TARGET" = deck ]; then
	# la CPU de la Deck (Zen 2: AVX2), sin multiplicaciones-sumas fusionadas: los mismos resultados
	export CXXFLAGS="-std=c++20 -O3 -g -march=x86-64-v3 -mtune=znver2 -ffp-contract=off $WARN"
	NAME_SUFFIX=steamdeck
else
	export CXXFLAGS="-std=c++20 -O2 -g $WARN"
	NAME_SUFFIX=linux-x86_64
fi
B=$D/$TARGET
mkdir -p $B/tmp
TMPDIR=$PWD/$B/tmp make -j"$(nproc)" M2="$M2" OBJ=$B/obj BIN=$B/bin SDL_CFLAGS="-I$DEPS/include" \
	SDL_LIBS="-L$DEPS/lib -lSDL3 -lpthread -ldl "'-Wl,-rpath,\$$ORIGIN/lib' \
	FT_CFLAGS="-I$DEPS/include/freetype2" FT_LIBS="$DEPS/lib/libfreetype.a" $B/bin/$EXE

# el paquete: <DIR>/
P=$B/$DIR
rm -rf "$P" && mkdir -p "$P/lib" "$P/roms" "$P/assets"
cp $B/bin/$EXE "$P/$EXE" && strip "$P/$EXE"
cp -L $DEPS/lib/libSDL3.so.0 "$P/lib/"
cp -R "$M2/assets/ui" "$M2/assets/fonts" "$P/assets/"
[ -d assets ] && cp -R assets/. "$P/assets/"
# nunca el vídeo del jugador (Last Bronx: assets/video/intro.mpg, de su disco; no está en git pero sí en su carpeta):
# assets/video/ fuera entera (su README.txt lo pone dist/extra, más abajo)
rm -rf "$P/assets/video"
# (el icono de SteamGridDB que bajó container.sh, si lo hay; si no, el nuestro)
if [ -s build/icon/icon.png ]; then cp build/icon/icon.png "$P/icon.png"; else cp assets/icon/icon.png "$P/icon.png"; fi
printf '#!/bin/sh\n# Lanzador (para Steam y el menú): arranca el juego desde su carpeta, donde guarda sus ajustes.\ncd "$(dirname "$0")" && exec ./%s "$@"\n' "$EXE" > "$P/$DIR.sh"
cp "$M2/tools/release/install.sh" "$M2/tools/release/steam-art.py" $D/LICENSES.txt dist/game.conf "$P/"
[ -f dist/art.conf ] && cp dist/art.conf "$P/"
cp dist/README.txt "$P/README.txt"
# lo que el juego añade al paquete tal cual (Last Bronx: convert-intro.sh, assets/video/README.txt)
[ -d dist/extra ] && cp -R dist/extra/. "$P/"
printf 'Put your %s (the MAME set of %s) here.\n' "$ZIP" "$NAME" > "$P/roms/README.txt"
echo "$VF2_VERSION" > "$P/VERSION"
chmod +x "$P/$EXE" "$P/$DIR.sh" "$P/install.sh"
[ -f "$P/convert-intro.sh" ] && chmod +x "$P/convert-intro.sh"
OUT=$D/$DIR-$VF2_VERSION-$NAME_SUFFIX.tar.gz
tar czf "$OUT" -C $B "$DIR"
ls -la "$OUT"
