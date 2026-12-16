#!/usr/bin/env python3
"""Build 96x96 indexed grayscale composites for region select stills.

Palette layout (shared with window text on BG palette 3):
  0 transparent/black, 1 white fill, 2 light gray, 3 dark text,
  4-15 gray ramp for the composite art.
"""
from PIL import Image
import os
import sys

out = os.path.join(os.path.dirname(__file__), "..", "graphics", "region_select")
os.makedirs(out, exist_ok=True)

# Prefer CLI args: src_hoenn src_kanto. Else look for sibling mock filenames.
if len(sys.argv) >= 3:
    pairs = [(sys.argv[1], "hoenn_composite.png"), (sys.argv[2], "kanto_composite.png")]
else:
    print("usage: _make_region_select_gfx.py <hoenn_src.png> <kanto_src.png>")
    sys.exit(1)

# RGB entries for indices 0..15
rgb = [
    (0, 0, 0),
    (255, 255, 255),
    (200, 200, 200),
    (80, 80, 80),
]
for i in range(12):
    v = int(i * 255 / 11)
    rgb.append((v, v, v))

palette = []
for r, g, b in rgb:
    palette.extend([r, g, b])

for src_path, dst_name in pairs:
    im = Image.open(src_path).convert("RGBA")
    assert im.size == (96, 96), (src_path, im.size)
    gray = Image.new("P", im.size)
    gray.putpalette(palette)
    px_src = im.load()
    px_dst = gray.load()
    for y in range(96):
        for x in range(96):
            r, g, b, a = px_src[x, y]
            if a < 16:
                px_dst[x, y] = 1  # window fill white
            else:
                lum = (r * 30 + g * 59 + b * 11) // 100
                # Map into gray ramp 4..15
                idx = 4 + (lum * 11) // 255
                if idx > 15:
                    idx = 15
                px_dst[x, y] = idx
    path = os.path.join(out, dst_name)
    gray.save(path)
    print("wrote", path, gray.size, gray.mode)
