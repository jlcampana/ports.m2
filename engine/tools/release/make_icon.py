#!/usr/bin/env python3
"""The app icon of a port: a few letters (SF, FV, DOA...) in ports.m2's own font (Barlow Condensed
Bold Italic, OFL) with a bevelled edge, on a faceted rounded tile. Drawn from scratch: nothing from
the game. Writes a 1024x1024 PNG (the window's icon and the package's icon.png; Steam shows the
SteamGridDB one instead).

    ../../engine/tools/release/make_icon.py <letters> <palette> <out.png>
    ../../engine/tools/release/make_icon.py --sheet <letters> <out.png>     every palette side by side

Palettes: see PALETTES (tile's two corners, letters' face, letters' edge).
"""
import math, os, random, sys
from PIL import Image, ImageDraw, ImageFilter, ImageFont, ImageChops

SS = 4
N = 1024 * SS
FONT = os.path.join(os.path.dirname(__file__), '..', '..', 'assets', 'fonts', 'BarlowCondensed-BoldItalic.ttf')

PALETTES = {
    'sonic':  ((20, 70, 210), (6, 16, 80), (255, 214, 30), (200, 40, 10)),    # blue tile, yellow letters, red edge
    'viper':  ((200, 20, 30), (40, 0, 10), (240, 240, 250), (40, 50, 80)),    # red tile, steel letters
    'doa':    ((25, 25, 30), (90, 10, 20), (250, 250, 255), (180, 20, 40)),   # black/crimson tile, white letters
    'gold':   ((18, 22, 70), (70, 20, 90), (255, 196, 40), (200, 60, 10)),
    'steel':  ((15, 60, 160), (10, 20, 60), (230, 235, 245), (90, 110, 150)),
}

def mix(a, b, t):
    return tuple(int(a[i] + (b[i] - a[i]) * t) for i in range(3))

def shade(c, k):
    return tuple(max(0, min(255, int(v * k))) for v in c)

def tile(pal, seed):
    """A rounded tile of triangles, each shaded along the diagonal gradient with some jitter."""
    a, b = pal[0], pal[1]
    img = Image.new('RGBA', (N, N), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    rnd = random.Random(seed)
    m = 100 * SS          # margin (room for the shadow)
    size = N - 2 * m
    cells = 6
    step = size / cells
    pts = {}
    for j in range(cells + 1):
        for i in range(cells + 1):
            jx = 0 if i in (0, cells) else rnd.uniform(-0.28, 0.28) * step
            jy = 0 if j in (0, cells) else rnd.uniform(-0.28, 0.28) * step
            pts[i, j] = (m + i * step + jx, m + j * step + jy)
    for j in range(cells):
        for i in range(cells):
            p00, p10, p01, p11 = pts[i, j], pts[i + 1, j], pts[i, j + 1], pts[i + 1, j + 1]
            for tri in ((p00, p10, p11), (p00, p11, p01)):
                cx = sum(p[0] for p in tri) / 3
                cy = sum(p[1] for p in tri) / 3
                t = ((cx - m) + (cy - m)) / (2 * size)
                c = shade(mix(a, b, t), rnd.uniform(0.86, 1.14))
                d.polygon(tri, fill=c + (255,))
    mask = Image.new('L', (N, N), 0)
    ImageDraw.Draw(mask).rounded_rectangle((m, m, N - m, N - m), radius=180 * SS, fill=255)
    out = Image.new('RGBA', (N, N), (0, 0, 0, 0))
    shadow = Image.new('RGBA', (N, N), (0, 0, 0, 0))
    ImageDraw.Draw(shadow).rounded_rectangle((m, m + 24 * SS, N - m, N - m + 24 * SS), radius=180 * SS, fill=(0, 0, 0, 150))
    out.alpha_composite(shadow.filter(ImageFilter.GaussianBlur(28 * SS)))
    out.paste(img, (0, 0), mask)
    # a light rim on the tile's top-left
    rim = Image.new('L', (N, N), 0)
    ImageDraw.Draw(rim).rounded_rectangle((m, m, N - m, N - m), radius=180 * SS, outline=255, width=10 * SS)
    rim = ImageChops.multiply(rim, Image.linear_gradient('L').rotate(45).resize((N, N)).point(lambda v: 255 - v))
    out.paste((255, 255, 255, 255), (0, 0), rim.point(lambda v: v // 3))
    return out

def letters(text, pal):
    """The letters, fitted to the tile, with a darker edge, a bevel light and a drop shadow."""
    face, edge = pal[2], pal[3]
    box = 640 * SS
    size = 900 * SS
    while True:
        font = ImageFont.truetype(FONT, size)
        l, t, r, b = font.getbbox(text)
        if r - l <= box * (1.25 if len(text) > 2 else 1.0) and b - t <= box:
            break
        size = int(size * 0.95)
    l, t, r, b = font.getbbox(text)
    x = (N - (r - l)) / 2 - l
    y = (N - (b - t)) / 2 - t
    mask = Image.new('L', (N, N), 0)
    ImageDraw.Draw(mask).text((x, y), text, font=font, fill=255)
    out = Image.new('RGBA', (N, N), (0, 0, 0, 0))
    # drop shadow
    sh = mask.filter(ImageFilter.GaussianBlur(14 * SS)).point(lambda v: v * 170 // 255)
    out.paste((0, 0, 0, 255), (16 * SS, 22 * SS), sh)
    # edge: the letters drawn again with a stroke
    grown = Image.new('L', (N, N), 0)
    ImageDraw.Draw(grown).text((x, y), text, font=font, fill=255, stroke_width=9 * SS, stroke_fill=255)
    out.paste(edge + (255,), (0, 0), grown)
    # face with a vertical gradient (lighter on top)
    grad = Image.linear_gradient('L').resize((N, N))
    facei = Image.composite(Image.new('RGBA', (N, N), shade(face, 1.08) + (255,)),
                            Image.new('RGBA', (N, N), shade(face, 0.82) + (255,)), grad.point(lambda v: 255 - v))
    out.paste(facei, (0, 0), mask)
    # bevel: light on the edges facing the top-left (the letters minus themselves moved down-right)
    light = ImageChops.subtract(mask, ImageChops.offset(mask, 5 * SS, 5 * SS))
    out.paste((255, 255, 255, 255), (0, 0), light.point(lambda v: v * 200 // 255))
    return out

def icon(text, pal_name):
    pal = PALETTES[pal_name]
    img = tile(pal, hash(text) & 0xffff)
    img.alpha_composite(letters(text, pal))
    return img.resize((1024, 1024), Image.LANCZOS)

if __name__ == '__main__':
    a = sys.argv[1:]
    if len(a) == 3 and a[0] == '--sheet':
        names = list(PALETTES)
        sheet = Image.new('RGBA', (256 * len(names), 256), (40, 40, 40, 255))
        for i, n in enumerate(names):
            sheet.alpha_composite(icon(a[1], n).resize((256, 256), Image.LANCZOS), (256 * i, 0))
        sheet.save(a[2])
    elif len(a) == 3:
        os.makedirs(os.path.dirname(os.path.abspath(a[2])), exist_ok=True)
        icon(a[0], a[1]).save(a[2])
    else:
        print(__doc__)
        sys.exit(2)
