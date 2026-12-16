#!/usr/bin/env python3
"""Force pure white backgrounds on region-select color composites."""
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
    # Pure white canvas; paste sprites with alpha.
    canvas = Image.new("RGBA", im.size, (255, 255, 255, 255))
    canvas.alpha_composite(im)
    # Quantize to 15 colors + reserve index 0 unused / index 1 white.
    rgb = canvas.convert("RGB")
    q = rgb.quantize(colors=15, method=Image.Quantize.MEDIANCUT)
    # Rebuild palette: slot 0 = white (also used as fill), shift others up... 
    # Simpler: convert to P with forced white at 0, then duplicate to keep gbagfx happy.
    pal = q.getpalette()[: 15 * 3]
    # Put pure white first
    out_pal = [255, 255, 255] + list(pal)
    while len(out_pal) < 48:
        out_pal.extend([0, 0, 0])

    # Map each pixel: if nearly white, use 0; else match to quantized color + 1
    src_px = rgb.load()
    q_px = q.load()
    out = Image.new("P", im.size)
    out.putpalette(out_pal)
    dst = out.load()
    for y in range(96):
        for x in range(96):
            r, g, b = src_px[x, y]
            if r >= 250 and g >= 250 and b >= 250:
                dst[x, y] = 0  # pure white bg
            else:
                dst[x, y] = q_px[x, y] + 1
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
