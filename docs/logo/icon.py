#!/usr/bin/env python3
# SPDX-License-Identifier: BSD-2-Clause
# The logo as an icon (python3 with PIL): the viper of logo.py drawn solid instead of as glow
# lines, so that it stays clean when small, with "tcc" in the ring as in the logo.
#   docs/logo/autarkeia-transparent.png  the 1024 px picture, transparent background
#   ICON.xpm (argument)  64x64 for xfiles' built-in icons (patches/xfiles: the live desktop's
#       installer shortcut).  XPM has only "None" for transparency, so the picture is reduced
#       (LANCZOS) and every pixel of at least half alpha kept opaque; the dark outline drawn
#       around the body keeps the edge clean on any wallpaper.  "tcc" is drawn at the icon's own
#       size (14 px DejaVu Sans Mono Bold, hinted by FreeType) with a 1-pixel dark outline:
#       reduced from the big picture it came out soft and small.
# The geometry (the body's centre line and width, the head, horns, eye, fang) is logo.py's.
# Usage: python3 docs/logo/icon.py [ICON.xpm]
import math, sys
from PIL import Image, ImageDraw, ImageFilter

K = 2.0                                     # 512-unit logo space -> 1024 px
cx, cy, R = 256.0, 236.0, 150.0
TH0, SPAN = -40.0, 318.0
def center(s):
    th = math.radians(TH0 - s * SPAN)
    r = R + 4.0 * math.sin(2 * math.pi * s * 2.0)
    return cx + r * math.cos(th), cy + r * math.sin(th), th
def width(s):
    if s < 0.14: return 22 + 16 * math.sin(s / 0.14 * math.pi / 2)
    if s < 0.80: return 38 + 3 * math.sin((s - 0.14) / 0.66 * math.pi)
    return 38 * (1 - ((s - 0.80) / 0.20)) ** 1.25 + 0.8
N = 600
spine = []
for i in range(N + 1):
    s = i / N; x, y, th = center(s)
    spine.append((x, y, math.cos(th), math.sin(th), width(s), s))
outer = [(x + nx * w / 2, y + ny * w / 2) for x, y, nx, ny, w, s in spine]
inner = [(x - nx * w / 2, y - ny * w / 2) for x, y, nx, ny, w, s in spine]
x0, y0, th0 = center(0.0); vx, vy = math.cos(th0), math.sin(th0)
REFF = 320.0; bx, by = x0 - vx * REFF, y0 - vy * REFF
def H(u, v):
    a = u / REFF
    dx, dy = vx * math.cos(a) - vy * math.sin(a), vy * math.cos(a) + vx * math.sin(a)
    return bx + dx * (REFF + v), by + dy * (REFF + v)
def flat(cmds, n=24):
    pts = []; cur = None
    for c in cmds:
        if c[0] == 'M': cur = (c[1], c[2]); pts.append(cur)
        elif c[0] == 'L': cur = (c[1], c[2]); pts.append(cur)
        else:
            p0 = cur; p1 = (c[1], c[2]); p2 = (c[3], c[4]); p3 = (c[5], c[6])
            for k in range(1, n + 1):
                t = k / n; m = 1 - t
                pts.append((m**3*p0[0] + 3*m*m*t*p1[0] + 3*m*t*t*p2[0] + t**3*p3[0],
                            m**3*p0[1] + 3*m*m*t*p1[1] + 3*m*t*t*p2[1] + t**3*p3[1]))
            cur = p3
    return [H(u, v) for u, v in pts]
w0 = width(0.0) / 2
head = [('M', 0, w0), ('C', 8, w0 + 1, 14, 18, 24, 19.5), ('C', 30, 20.5, 36, 19.5, 40, 19),
        ('C', 46, 18.5, 50, 18, 54, 15.5), ('C', 59, 12.5, 63, 9.5, 66, 6), ('C', 68.5, 3, 68, -0.5, 65, -1.5),
        ('C', 52, -2.5, 36, -3, 22, -4.5), ('L', 56, -25), ('C', 60, -27.5, 60.5, -31, 56.5, -31.5),
        ('C', 44, -31, 30, -26, 20, -21), ('C', 12, -17, 6, -w0 - 1, 0, -w0)]
horn_near = [('M', 37, 19.2), ('C', 38, 27, 36.5, 33, 32, 39.5), ('C', 37.5, 34, 42, 27, 45, 18.8)]
horn_far = [('M', 31, 20), ('C', 31, 25, 29.5, 29.5, 26.5, 33.5), ('C', 30.5, 30, 33.5, 26, 35.5, 19.8)]
fang = [('M', 57, -2.0), ('C', 58, -8, 56.5, -13, 52, -16.5), ('C', 54, -12, 53.5, -7, 52, -2.4)]
stripe = [('M', 37.5, 5.5), ('C', 33, 3, 28, 0, 23.5, -3)]
eye = H(43.5, 9.0); eye_r = 6.2
pa, pb = H(43.5, 13.2), H(43.5, 4.8)

def P(pts): return [(x * K, y * K) for x, y in pts]

def draw_viper(img, colors, outline=8, scale_detail=True):
    """the viper on img (1024x1024 RGBA): body, belly, blotches, scales, head; outline in px"""
    d = ImageDraw.Draw(img)
    body = P(outer[::-1] + flat(head) + inner)
    oc = colors['outline']
    # outline: the body drawn fat in the outline colour first
    d.polygon(body, fill=oc)
    d.line(body + [body[0]], fill=oc, width=outline * 2, joint="curve")
    for hp in (horn_near, horn_far):
        hpt = P(flat(hp)); d.polygon(hpt, fill=oc); d.line(hpt + [hpt[0]], fill=oc, width=outline * 2, joint="curve")
    # the body itself: back colour, the belly band lighter along the inner edge
    d.polygon(body, fill=colors['back'])
    belly = []
    for x, y, nx, ny, w, s in spine:
        if s < 0.03: continue
        belly.append((x - nx * w * 0.5, y - ny * w * 0.5))
    belly2 = [(x - nx * w * 0.5 + nx * w * 0.34, y - ny * w * 0.5 + ny * w * 0.34) for x, y, nx, ny, w, s in spine if s >= 0.03]
    d.polygon(P(belly + belly2[::-1]), fill=colors['belly'])
    # shading: a darker band along the back's outer edge, a highlight stripe on the back
    shade = [(x + nx * w * 0.5, y + ny * w * 0.5) for x, y, nx, ny, w, s in spine]
    shade2 = [(x + nx * w * 0.36, y + ny * w * 0.36) for x, y, nx, ny, w, s in spine]
    d.polygon(P(shade + shade2[::-1]), fill=colors['dark'])
    hl = [(x + nx * w * 0.02, y + ny * w * 0.02) for x, y, nx, ny, w, s in spine if 0.02 < s < 0.9]
    d.line(P(hl), fill=colors['hi'], width=int(3.2 * K), joint="curve")
    # saddle blotches on the back
    s = 0.07
    while s < 0.9:
        x, y, th = center(s); w = width(s); nx, ny = math.cos(th), math.sin(th)
        px, py = x + nx * w * 0.16, y + ny * w * 0.16
        rx, ry = w * 0.20, w * 0.13
        a = th + math.pi / 2
        poly = [(px + rx * math.cos(t) * math.cos(a) - ry * math.sin(t) * math.sin(a),
                 py + rx * math.cos(t) * math.sin(a) + ry * math.sin(t) * math.cos(a)) for t in [i * math.pi / 12 for i in range(24)]]
        d.polygon(P(poly), fill=colors['blotch'])
        s += w * 1.3 / (R * math.radians(SPAN))
    # ventral scale lines on the belly
    if scale_detail:
        acc = 0.0
        for i in range(1, len(spine)):
            x, y, nx, ny, w, s = spine[i]
            if s < 0.05 or s > 0.95: continue
            acc += math.hypot(x - spine[i - 1][0], y - spine[i - 1][1])
            if acc >= 9.0:
                acc = 0.0
                a = (x - nx * w * 0.5, y - ny * w * 0.5); b = (x - nx * w * 0.17, y - ny * w * 0.17)
                d.line(P([a, b]), fill=colors['scale'], width=int(1.6 * K))
    # the head: horns, the dark eye stripe, the eye with a slit pupil, a fang
    for hp in (horn_far, horn_near):
        d.polygon(P(flat(hp)), fill=colors['horn'])
    d.line(P(flat(stripe)), fill=colors['dark'], width=int(3 * K))
    ex, ey = eye[0] * K, eye[1] * K; r = eye_r * K
    d.ellipse((ex - r - 3, ey - r - 3, ex + r + 3, ey + r + 3), fill=oc)
    d.ellipse((ex - r, ey - r, ex + r, ey + r), fill=colors['eye'])
    d.line(P([pa, pb]), fill=oc, width=int(2.6 * K))
    d.polygon(P(flat(fang)), fill=colors['fang'])
    return img

def bbox_fit(img, size, margin):
    """crop to the drawing, centre it square with a margin, scale to size (LANCZOS)"""
    bb = img.getbbox(); c = img.crop(bb)
    side = max(c.size); sq = Image.new("RGBA", (side, side), (0, 0, 0, 0))
    sq.paste(c, ((side - c.width) // 2, (side - c.height) // 2))
    inner = size - 2 * margin
    out = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    out.paste(sq.resize((inner, inner), Image.LANCZOS), (margin, margin))
    return out

def harden(img, thr=128):
    """XPM transparency: alpha on/off; colours un-premultiplied where kept"""
    px = img.load()
    for y in range(img.height):
        for x in range(img.width):
            r, g, b, a = px[x, y]
            px[x, y] = (r, g, b, 255) if a >= thr else (0, 0, 0, 0)
    return img


COLORS = dict(outline=(4, 18, 28, 255), back=(22, 196, 222, 255), dark=(8, 104, 124, 255), hi=(150, 246, 255, 255),
              belly=(206, 251, 255, 255), blotch=(10, 130, 152, 255), scale=(96, 196, 210, 255),
              horn=(22, 196, 222, 255), eye=(255, 206, 46, 255), fang=(255, 255, 255, 255))
BOLD = "/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf"
CYAN, DARK = (0, 229, 255, 255), (4, 18, 28, 255)


def tcc(img, cx, cy, px, outline):
    from PIL import ImageFont
    d = ImageDraw.Draw(img)
    f = ImageFont.truetype(BOLD, px)
    l, t, r, b = d.textbbox((0, 0), "tcc", font=f, stroke_width=outline)
    d.text((round(cx - (r - l) / 2 - l), round(cy - (b - t) / 2 - t)), "tcc", font=f, fill=CYAN,
           stroke_width=outline, stroke_fill=DARK)


if __name__ == "__main__":
    import os
    here = os.path.dirname(os.path.abspath(__file__))
    big = draw_viper(Image.new("RGBA", (1024, 1024), (0, 0, 0, 0)), COLORS, outline=9)
    # the 64 px icon: the ring's centre (logo.py's cx, cy) through the same crop and scale
    margin = 3
    bb = big.getbbox()
    w, h = bb[2] - bb[0], bb[3] - bb[1]
    side = max(w, h)
    k = (64 - 2 * margin) / side
    icx = margin + (side - w) / 2 * k + (cx * K - bb[0]) * k
    icy = margin + (side - h) / 2 * k + (cy * K - bb[1]) * k
    icon = harden(bbox_fit(big, 64, margin))
    tcc(icon, icx, icy, 14, 1)
    icon = harden(icon)
    pic = big.copy()
    tcc(pic, cx * K, cy * K, 150, 10)
    pic.crop(pic.getbbox()).save(os.path.join(here, "autarkeia-transparent.png"))
    if len(sys.argv) > 1:
        # at most 255 colours (median cut over the opaque pixels): invisible at this size, a
        # small table in xfiles; the transparent pixels are ".."
        opaque = Image.new("RGB", (64, 64))
        opaque.paste(icon.convert("RGB"))
        q = opaque.quantize(255, method=Image.Quantize.MEDIANCUT).convert("RGB")
        icon = Image.merge("RGBA", (*q.split(), icon.getchannel("A")))
        cols = sorted({icon.getpixel((x, y)) for y in range(64) for x in range(64) if icon.getpixel((x, y))[3]})
        chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789#+@$%&*=-;:>,<"
        codes = {c: chars[i // len(chars)] + chars[i % len(chars)] for i, c in enumerate(cols)}
        with open(sys.argv[1], "w") as f:
            f.write("/* XPM */\n/* the Autarkeia OS logo as an icon (docs/logo/icon.py), BSD-2-Clause */\n")
            f.write('static char * autarkeia_xpm[] = {\n"64 64 %d 2",\n".. c None",\n' % (len(cols) + 1))
            for c in cols:
                f.write('"%s c #%02X%02X%02X",\n' % (codes[c], c[0], c[1], c[2]))
            rows = ["".join(codes[icon.getpixel((x, y))] if icon.getpixel((x, y))[3] else ".." for x in range(64))
                    for y in range(64)]
            f.write(",\n".join('"%s"' % r for r in rows))
            f.write("};\n")
        print("%s: %d colours" % (sys.argv[1], len(cols)))
