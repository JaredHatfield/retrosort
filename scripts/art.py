from PIL import Image, ImageDraw
from font import FONT_GLYPHS

colors = "110e29 231940 38285b fff4d6 ffd342 ff5483 57efde a897d7 553779 823f63 b35857 e78558 ffb96b 4573e7 24379b 78cfff 807eae c6c6e7 ffffff 348f97 99ec58 53613e c22e62 773da6 b975fd 47486f 09091d".split()


def emit(name, values, t="unsigned char"):
    print("static const", t, name, "[]={", ",".join(map(str, values)), "};")


emit(
    "palette",
    [
        sum((int(h[i : i + 2], 16) >> 3) << (5 * (i // 2)) for i in (0, 2, 4))
        for h in colors
    ],
    "unsigned short",
)
emit(
    "font",
    [
        int(row.replace("+", "0").replace(".", "0").replace("#", "1"), 2)
        for i in range(32, 128)
        for row in FONT_GLYPHS.get(chr(i), FONT_GLYPHS[" "])[:7]
    ],
)
sprites = []


def start():
    global im, d, r, l, e
    im = Image.new("L", (22, 22))
    d = ImageDraw.Draw(im)
    r = d.rectangle
    l = d.line
    e = d.ellipse


def finish():
    # Dark keyline around the silhouette
    for y in range(22):
        for x in range(22):
            v = im.getpixel((x, y))
            if not v and any(
                im.getpixel((a, b))
                for a, b in [(x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)]
                if 0 <= a < 22 and 0 <= b < 22
            ):
                v = 26
            sprites.append(v)


def cross(x, y):
    r((x - 1, y - 3, x + 1, y + 3), 1)
    r((x - 3, y - 1, x + 3, y + 1), 1)


# Rental clamshell with ticket stripe
start()
r((4, 2, 17, 20), 14)
r((5, 1, 16, 18), 13)
r((6, 2, 6, 17), 15)
r((8, 2, 15, 2), 18)
d.polygon([(5, 9), (16, 5), (16, 11), (5, 15)], 4)
l((8, 11, 14, 9), 14, 2)
r((11, 16, 15, 16), 3)
finish()
# Gamepad
start()
l([(11, 10), (11, 6), (15, 6), (15, 3), (9, 3)], 16, 2)
for x in [1, 12]:
    d.rounded_rectangle((x, 9, x + 8, 20), 3, 16)
d.rounded_rectangle((1, 8, 20, 17), 4, 17)
l((4, 8, 17, 8), 18)
cross(6, 13)
for x, y, c in [(13, 13, 13), (16, 11, 5)]:
    e((x, y, x + 2, y + 2), c)
finish()
# Pocket phone
start()
r((7, 1, 8, 6), 25)
d.rounded_rectangle((5, 4, 16, 20), 3, 19)
r((6, 5, 14, 18), 6)
r((8, 5, 12, 5), 1)
r((7, 7, 14, 12), 21)
r((8, 8, 13, 10), 20)
for y in (14, 16, 18):
    for x in (7, 10, 13):
        r((x, y, x + 1, y), 1)
finish()
# Pink floppy
start()
r((2, 4, 19, 20), 22)
r((2, 3, 18, 18), 5)
r((5, 3, 15, 9), 17)
r((11, 4, 13, 8), 25)
r((5, 12, 16, 19), 3)
for y in (14, 16):
    l((7, y, 14, y), 10)
r((3, 4, 3, 10), 3)
finish()
# Portable console
start()
d.rounded_rectangle((4, 1, 17, 20), 2, 11)
r((4, 2, 16, 18), 4)
r((5, 3, 15, 12), 1)
r((6, 4, 14, 10), 19)
l((7, 8, 10, 5), 6, 2)
cross(8, 15)
r((13, 15, 14, 16), 22)
r((15, 13, 16, 14), 22)
finish()
# Purple CRT
start()
r((6, 18, 15, 20), 16)
d.rounded_rectangle((1, 4, 20, 18), 3, 23)
d.rounded_rectangle((1, 3, 19, 16), 2, 24)
d.rounded_rectangle((2, 4, 15, 15), 2, 1)
d.rounded_rectangle((3, 5, 14, 14), 2, 13)
l((4, 10, 8, 6), 15, 2)
l((7, 11, 11, 7), 18)
r((17, 6, 18, 8), 4)
r((17, 12, 18, 13), 20)
finish()
# Cassette
start()
r((1, 6, 20, 20), 25)
r((1, 5, 20, 18), 11)
r((2, 6, 19, 14), 3)
r((2, 6, 19, 8), 5)
r((4, 9, 17, 13), 1)
for x in (6, 15):
    e((x - 1, 10, x + 1, 12), 18)
r((5, 16, 16, 18), 10)
finish()
# Disc
start()
e((1, 1, 20, 20), 16)
e((1, 1, 19, 19), 17)
for a, c in [(15, 6), (55, 18), (135, 24), (195, 6), (235, 18), (315, 5)]:
    d.pieslice((2, 2, 18, 18), a, a + 26, c)
e((7, 7, 13, 13), 25)
e((9, 9, 11, 11), 1)
finish()
# Game cart
start()
r((2, 6, 19, 20), 19)
r((3, 4, 18, 18), 20)
r((6, 7, 15, 16), 21)
r((7, 8, 14, 13), 15)
d.polygon([(7, 14), (10, 10), (14, 14)], 14)
r((4, 5, 17, 5), 3)
r((6, 19, 15, 19), 4)
finish()
emit("items", sprites)
