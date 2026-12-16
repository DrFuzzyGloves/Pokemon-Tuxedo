#!/usr/bin/env python3
from PIL import Image
import os

assets = (
    "/mnt/c/Users/joshl/AppData/Roaming/Cursor/User/globalStorage/"
    "anysphere.cursor-agent-worker/worker-data/"
    "cursor-agent-worker-d9972fd86b/projects/"
    "wsl-localhost-Ubuntu-home-joshl08-pokeemerald-expansion-pokeemerald-expansion/assets"
)
out = "/home/joshl08/Pokemon-Tuxedo/graphics/region_select"
os.makedirs(out, exist_ok=True)

pairs = [
    ("4136b565-7d81-478f-936f-bbfa3f7f3e05.png", "hoenn_composite.png"),
    ("105f5faa-383c-42f7-ac8a-bc07fa6940c2.png", "kanto_composite.png"),
]

# 16-entry grayscale palette for gbagfx 4bpp (index 0 = light fill / transparent-ish)
palette = []
for i in range(16):
    v = int(i * 255 / 15)
    palette.extend([v, v, v])

for src_name, dst_name in pairs:
    im = Image.open(os.path.join(assets, src_name)).convert("RGBA")
    assert im.size == (96, 96), im.size
    gray = Image.new("P", im.size)
    gray.putpalette(palette)
    px_src = im.load()
    px_dst = gray.load()
    for y in range(96):
        for x in range(96):
            r, g, b, a = px_src[x, y]
            if a < 16:
                # map near-transparent to lightest gray (window fill-adjacent)
                px_dst[x, y] = 1
            else:
                lum = (r * 30 + g * 59 + b * 11) // 100
                idx = 1 + (lum * 14) // 255  # keep 0 unused-ish; 1..15
                if idx > 15:
                    idx = 15
                px_dst[x, y] = idx
    path = os.path.join(out, dst_name)
    gray.save(path)
    print("wrote", path, gray.size, gray.mode)
