#!/usr/bin/env python3
# SPDX-License-Identifier: BSD-2-Clause
# Makes the logo's transparent forms from tinycc-os-logo-512.png (python3 with PIL):
#   docs/logo/autarkeia-transparent.png  the viper and "tcc" without the plate, the grid, the
#       tick ring and the title: each pixel's alpha from its cyan over the plate's colour, so
#       the glow stays soft (the faint grid lines fall below the threshold); cropped
#   ICON.xpm (argument)  a 64x64 XPM of it for xfiles' built-in icons (patches/xfiles: the
#       desktop's installer shortcut): XPM has only "None" for transparency, so the pixels of
#       at least 35% alpha are the logo's cyan and a 1-pixel dark edge around them keeps the
#       outline visible on light wallpapers
# Usage: python3 docs/logo/icon.py [ICON.xpm]
import os
import sys
from PIL import Image, ImageFilter

here = os.path.dirname(os.path.abspath(__file__))
src = Image.open(os.path.join(here, "tinycc-os-logo-512.png")).convert("RGBA")
cx, cy, keep_r = 256, 236, 188          # the viper's ring (logo.py: cx, cy; R 150 + body + glow)
plate = (6, 10, 19)                     # logo.py's plate colour #060a13
cyan = (0, 229, 255)                    # logo.py's C
px = src.load()
out = Image.new("RGBA", src.size, (0, 0, 0, 0))
o = out.load()
for y in range(src.height):
    for x in range(src.width):
        r, g, b, a = px[x, y]
        if a < 255 or (x - cx) ** 2 + (y - cy) ** 2 > keep_r ** 2:
            continue
        v = max(g - plate[1], b - plate[2])
        al = max(0, min(255, (v - 40) * 255 // 160))
        if al:
            o[x, y] = cyan + (al,)
out = out.crop(out.getbbox())
out.save(os.path.join(here, "autarkeia-transparent.png"))

if len(sys.argv) > 1:
    side = max(out.size)
    sq = Image.new("RGBA", (side, side), (0, 0, 0, 0))
    sq.paste(out, ((side - out.width) // 2, (side - out.height) // 2))
    ic = Image.new("RGBA", (64, 64), (0, 0, 0, 0))
    ic.paste(sq.resize((58, 58), Image.LANCZOS), (3, 3))
    solid = ic.getchannel("A").point(lambda v: 255 if v >= 90 else 0)
    edge = solid.filter(ImageFilter.MaxFilter(3))
    rows = []
    for y in range(64):
        rows.append("".join("." if solid.getpixel((x, y)) else "#" if edge.getpixel((x, y)) else " " for x in range(64)))
    with open(sys.argv[1], "w") as f:
        f.write('/* XPM */\n/* the Autarkeia OS logo (docs/logo/icon.py), BSD-2-Clause */\n')
        f.write('static char * autarkeia_xpm[] = {\n"64 64 3 1",\n" \tc None",\n".\tc #00E5FF",\n"#\tc #04141E",\n')
        f.write(",\n".join('"%s"' % r for r in rows))
        f.write("};\n")
