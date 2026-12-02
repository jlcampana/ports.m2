#!/usr/bin/env bash
# El icono del juego desde SteamGridDB (el "icon" de dist/art.conf), en build/icon/icon.png: la ventana y el paquete
# lo usan en lugar del nuestro (assets/icon/icon.png, que queda si no se puede bajar). No se versiona, como el resto
# de las imágenes de SteamGridDB. Un .ico se pasa a PNG (su imagen más grande); uno de menos de 256 se amplía a 256.
# La URL puede llevar un recorte, #crop=x0,y0,x1,y1 (otra imagen del juego cuando su icono no vale: Fighting Vipers,
# la cara de Honey de su portada cuadrada); el fragmento no llega al servidor.
#
#   ../../engine/tools/art/fetch-icon.sh        (desde games/<juego>)
set -uo pipefail
OUT=build/icon/icon.png
[[ -s "$OUT" ]] && exit 0
URL=$(awk '$1 == "icon" { print $2 }' dist/art.conf 2>/dev/null)
[[ -n "$URL" ]] || exit 0
mkdir -p build/icon
CROP=""; [[ "$URL" == *'#crop='* ]] && CROP=${URL##*#crop=} && URL=${URL%%#*}
TMP=build/icon/download.${URL##*.}
if ! curl -fsSL --max-time 60 -o "$TMP" "$URL"; then
	rm -f "$TMP"; echo "fetch-icon: couldn't download the SteamGridDB icon; the game's own stays" >&2; exit 0
fi
if python3 - "$TMP" "$OUT" "$CROP" <<'PY'
import sys
from PIL import Image
im = Image.open(sys.argv[1])
if im.format == 'ICO':
    im = im.ico.getimage(max(im.ico.sizes(), key=lambda s: s[0] * s[1]))
im = im.convert('RGBA')
if sys.argv[3]: im = im.crop(tuple(int(v) for v in sys.argv[3].split(',')))
if im.width < 256: im = im.resize((256, 256 * im.height // im.width), Image.LANCZOS)
im.save(sys.argv[2])
PY
then rm -f "$TMP"
elif [[ "$TMP" == *.png ]]; then mv "$TMP" "$OUT"
else rm -f "$TMP"; echo "fetch-icon: couldn't convert the SteamGridDB icon (python3 with PIL); the game's own stays" >&2
fi
exit 0
