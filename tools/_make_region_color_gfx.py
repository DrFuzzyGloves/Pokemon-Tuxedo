#!/usr/bin/env python3
"""Build 16-color 96x96 color composites for selected region panels."""
from PIL import Image
import os
import sys

ASSETS = (
    r"C:\Users\joshl\AppData\Roaming\Cursor\User\globalStorage"
    r"\anysphere.cursor-agent-worker\worker-data"
    r"\cursor-agent-worker-d9972fd86b\projects"
    r"\wsl-localhost-Ubuntu-home-joshl08-pokeemerald-expansion-pokeemerald-expansion"
    r"\assets"
)
OUT = os.path.join(os.path.dirname(__file__), "..", "graphics", "region_select")

pairs = [
    ("4136b565-7d81-478f-936f-bbfa3f7f3e05.png", "hoenn_composite_color.png"),
    ("105f5faa-383c-42f7-ac8a-bc07fa6940c2.png", "kanto_composite_color.png"),
]


def quantize_gba(im: Image.Image) -> Image.Image:
    """RGBA 96x96 -> 4bpp-friendly 16-color paletted image (index 0 = transparent/fill)."""
    assert im.size == (96, 96), im.size
    rgba = im.convert("RGBA")
    # Composite onto light fill so transparent becomes white-ish for window fill match
    bg = Image.new("RGBA", rgba.size, (248, 248, 248, 255))
    composed = Image.alpha_composite(bg, rgba)
    # Quantize to 15 colors + reserve index 0 as pure white fill twin
    q = composed.convert("RGB").quantize(colors=15, method=Image.Quantize.MEDIANCUT)
    pal = q.getpalette()[: 15 * 3]
    # Build final 16-entry palette: 0 = white fill, 1..15 = quantized
    out_pal = [248, 248, 248] + list(pal)
    while len(out_pal) < 48:
        out_pal.extend([0, 0, 0])
    out = Image.new("P", q.size)
    out.putpalette(out_pal)
    src = q.load()
    dst = out.load()
    for y in range(96):
        for x in range(96):
            dst[x, y] = src[x, y] + 1  # shift into 1..15
    return out


def main():
    os.makedirs(OUT, exist_ok=True)
    for src_name, dst_name in pairs:
        src = os.path.join(ASSETS, src_name)
        if not os.path.isfile(src):
            print("missing", src, file=sys.stderr)
            sys.exit(1)
        im = Image.open(src)
        out = quantize_gba(im)
        path = os.path.join(OUT, dst_name)
        out.save(path)
        print("wrote", path, out.mode, out.size)


if __name__ == "__main__":
    main()
