#!/usr/bin/env python3
"""Pixel-exact SGE logo for the 200x200 Watchy display.

The logo's typeface is monospaced, so instead of downsampling the SVG (which gives
uneven 2-3 px strokes) the logo is rebuilt on a pixel grid from hand-drawn glyphs:

  glyphs   11x16 px, 3 px vertical / 2 px horizontal strokes, letter pitch 14 px (3 px gap)
  lines    19 px apart (3 px gap); rows 1+2 start at x=34, row 3 at x=8
  cross    24x24 outline, 1 px line, three 8 px arms; its left arm edge lines up
           with the E of ENTERPRISE, as in assets/sge-logo.svg

  tools/pixel_logo.py              writes WatchFace/sge_logo.h and assets/sge-logo-pixels.txt
  tools/pixel_logo.py --preview x.png   also writes an enlarged preview

Edit a glyph below ('#' = black) and rerun to change the logo.
"""
import argparse
import os

GLYPHS = {
    "S": """
..#######..
.#########.
####...####
###.....###
###.....###
####.......
.########..
..########.
.......####
........###
........###
###.....###
###.....###
####...####
.#########.
..#######..""",
    "W": """
###.....###
###.....###
###.....###
###.....###
###.....###
###.....###
###.###.###
###.###.###
###.###.###
#####.#####
#####.#####
#####.#####
####...####
####...####
####...####
####...####""",
    "I": """
.#########.
.#########.
....###....
....###....
....###....
....###....
....###....
....###....
....###....
....###....
....###....
....###....
....###....
....###....
.#########.
.#########.""",
    "T": """
###########
###########
....###....
....###....
....###....
....###....
....###....
....###....
....###....
....###....
....###....
....###....
....###....
....###....
....###....
....###....""",
    "Z": """
###########
###########
.......####
.......####
......####.
.....####..
.....####..
....####...
...####....
...####....
..####.....
.####......
.####......
####.......
###########
###########""",
    "E": """
###########
###########
###........
###........
###........
###........
###........
#########..
#########..
###........
###........
###........
###........
###........
###########
###########""",
    "R": """
#########..
##########.
###....####
###.....###
###.....###
###.....###
###.....###
###....####
##########.
#########..
###...###..
###...###..
###....###.
###....###.
###.....###
###.....###""",
    "L": """
###........
###........
###........
###........
###........
###........
###........
###........
###........
###........
###........
###........
###........
###........
###########
###########""",
    "A": """
....###....
....###....
...#####...
...#####...
...#####...
..###.###..
..###.###..
..###.###..
..###.###..
.###...###.
.#########.
.#########.
.###...###.
###.....###
###.....###
###.....###""",
    "N": """
#####...###
#####...###
#####...###
#####...###
###.##..###
###.##..###
###.##..###
###.##..###
###..##.###
###..##.###
###..##.###
###..##.###
###...#####
###...#####
###...#####
###...#####""",
    "D": """
#########..
##########.
###....####
###.....###
###.....###
###.....###
###.....###
###.....###
###.....###
###.....###
###.....###
###.....###
###.....###
###....####
##########.
#########..""",
    "G": """
..#######..
.#########.
####...####
###.....###
###.....###
###........
###........
###...#####
###...#####
###.....###
###.....###
###.....###
###.....###
####...####
.#########.
..#######..""",
    "O": """
..#######..
.#########.
####...####
###.....###
###.....###
###.....###
###.....###
###.....###
###.....###
###.....###
###.....###
###.....###
###.....###
####...####
.#########.
..#######..""",
    "B": """
#########..
##########.
###....####
###.....###
###.....###
###.....###
###....####
#########..
##########.
###....####
###.....###
###.....###
###.....###
###....####
##########.
#########..""",
    "P": """
#########..
##########.
###....####
###.....###
###.....###
###.....###
###.....###
###....####
##########.
#########..
###........
###........
###........
###........
###........
###........""",
}

GLYPH_W, GLYPH_H = 11, 16
PITCH = 14       # glyph width + 3 px gap
LINE = 19        # glyph height + 3 px gap
CROSS = 24       # outer size; arms are CROSS/3 wide
ROWS = [         # (x of first glyph, text)
    (34, "SWITZERLAND"),
    (34, "GLOBAL"),
    (8, "ENTERPRISE"),
]


def build():
    width = max(x + (len(t) - 1) * PITCH + GLYPH_W for x, t in ROWS)
    height = (len(ROWS) - 1) * LINE + GLYPH_H
    px = [[False] * width for _ in range(height)]

    # cross outline: the boundary of the union of a vertical and a horizontal bar
    a = CROSS // 3
    inside = lambda x, y: 0 <= x < CROSS and 0 <= y < CROSS and (a <= x < 2 * a or a <= y < 2 * a)
    for y in range(CROSS):
        for x in range(CROSS):
            if inside(x, y) and not all(inside(x + dx, y + dy)
                                        for dx in (-1, 0, 1) for dy in (-1, 0, 1)):
                px[y][x] = True

    for row, (x0, text) in enumerate(ROWS):
        for i, ch in enumerate(text):
            g = GLYPHS[ch].strip("\n").split("\n")
            assert len(g) == GLYPH_H and all(len(r) == GLYPH_W for r in g), f"glyph {ch} is not {GLYPH_W}x{GLYPH_H}"
            for gy, line in enumerate(g):
                for gx, c in enumerate(line):
                    if c == "#":
                        px[row * LINE + gy][x0 + i * PITCH + gx] = True
    return px


def write_header(px, path, name):
    h, w = len(px), len(px[0])
    data = []
    for row in px:
        for xb in range(0, w, 8):
            data.append(sum(0x80 >> b for b in range(8) if xb + b < w and row[xb + b]))
    lines = [", ".join(f"0x{v:02X}" for v in data[i:i + 16]) for i in range(0, len(data), 16)]
    N = name.upper()
    with open(path, "w") as f:
        f.write("// Generated by tools/pixel_logo.py (pixel-drawn SGE logo). Do not edit; regenerate.\n")
        f.write(f"#ifndef {N}_H\n#define {N}_H\n\n#include <Arduino.h>\n\n")
        f.write(f"const uint16_t {N}_WIDTH = {w};\nconst uint16_t {N}_HEIGHT = {h};\n\n")
        f.write(f"// {w}x{h}, 1 bit per pixel, MSB first, rows padded to whole bytes (display.drawBitmap)\n")
        f.write(f"const unsigned char {name}[] PROGMEM = {{\n  " + ",\n  ".join(lines) + "\n};\n\n#endif\n")


def main():
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    ap = argparse.ArgumentParser()
    ap.add_argument("--header", default=os.path.join(root, "WatchFace", "sge_logo.h"))
    ap.add_argument("--txt", default=os.path.join(root, "assets", "sge-logo-pixels.txt"))
    ap.add_argument("--preview", help="write an enlarged PNG preview (needs Pillow)")
    ap.add_argument("--scale", type=int, default=4)
    a = ap.parse_args()

    px = build()
    write_header(px, a.header, "sge_logo")
    with open(a.txt, "w") as f:
        f.write("\n".join("".join("#" if p else "." for p in row) for row in px) + "\n")
    if a.preview:
        from PIL import Image
        img = Image.new("L", (len(px[0]), len(px)), 255)
        img.putdata([0 if p else 255 for row in px for p in row])
        img.resize((img.width * a.scale, img.height * a.scale), Image.NEAREST).save(a.preview)
    print(f"{a.header}: {len(px[0])}x{len(px)}")


if __name__ == "__main__":
    main()
