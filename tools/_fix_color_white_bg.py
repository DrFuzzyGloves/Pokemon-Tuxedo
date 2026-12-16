#!/usr/bin/env python3
"""Build color composites with white backdrop on index 15 (opaque), matching gray stills.

GBA BG pixel value 0 is transparent — never store the bright backdrop there.
"""
from PIL import Image
import os

OUT = os.path.join(os.path.dirname(__file__), "..", "graphics", "region_select")
ASSETS = (
    r"C:\Users\joshl\AppData\Roaming\Cursor\User\globalStorage"
    r"\anysphere.cursor-agent-worker\worker-data"
    r"\cursor-agent-worker-d9972fd86b\projects"
    r"\wsl-localhost-Ubuntu-home-joshl08-pokeemerald-expansion-pokeemerald-expansion"
    r"\assets"
)

pairs = [
    ("4136b565-7d81-478f-936f-bbfa3f7f3e05.png", "hoenn_composite_color.png"),
    ("105f5faa-383c-42f7-ac8a-bc07fa6940c2.png", "kanto_composite_color.png"),
]


def make_color(src_path: str) -> Image.Image:
    im = Image.open(src_path).convert("RGBA")
    assert im.size == (96, 96), im.size
    canvas = Image.new("RGBA", im.size, (255, 255, 255, 255))
    canvas.alpha_composite(im)
    rgb = canvas.convert("RGB")
    # 14 art colors + reserved slots 0 and 15 (transparent / white backdrop)
    q = rgb.quantize(colors=14, method=Image.Quantize.MEDIANCUT)
    qpal = list(q.getpalette()[: 14 * 3])
    # Palette: 0 = black (unused/transparent), 1-14 = art, 15 = pure white backdrop
    out_pal = [0, 0, 0] + qpal
    while len(out_pal) < 45:
        out_pal.extend([0, 0, 0])
    out_pal = out_pal[:45] + [255, 255, 255]  # index 15 must be white (not 16!)

    src_px = rgb.load()
    q_px = q.load()
    out = Image.new("P", im.size)
    out.putpalette(out_pal)
    dst = out.load()
    for y in range(96):
        for x in range(96):
            r, g, b = src_px[x, y]
            if r >= 248 and g >= 248 and b >= 248:
                dst[x, y] = 15
            else:
                # q indices 0..13 → store as 1..14
                idx = q_px[x, y] + 1
                if idx >= 15:
                    idx = 14
                dst[x, y] = idx
    return out


def main():
    os.makedirs(OUT, exist_ok=True)
    for src_name, dst_name in pairs:
        src = os.path.join(ASSETS, src_name)
        out = make_color(src)
        path = os.path.join(OUT, dst_name)
        out.save(path)
        print("wrote", path)


if __name__ == "__main__":
    main()
