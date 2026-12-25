# Draws the README and mod page art: python tools/make_images.py <repo folder>
# From docs/screenshots/*-src.png (in-game shots): docs/banner.png (1280x720), docs/snow-parking.png and
# docs/snow-park.png (1280x720), docs/gallery-key.png (1280x720) and docs/icon.png (256x256). Needs Pillow and Windows fonts.
import math
import sys

from PIL import Image, ImageDraw, ImageEnhance, ImageFilter, ImageFont

root = sys.argv[1]
docs = root + '/docs/'
PURPLE, MAGENTA, ORANGE = (0x8a, 0x24, 0x8f), (0xc9, 0x34, 0x9b), (0xf7, 0x8f, 0x5a)
BOLD, REG = 'C:/Windows/Fonts/segoeuib.ttf', 'C:/Windows/Fonts/segoeui.ttf'
S = 3  # supersampling for smooth text


def font(path, size):
    return ImageFont.truetype(path, size * S)


def lerp(a, b, t):
    return tuple(int(a[i] + (b[i] - a[i]) * t) for i in range(3))


def cover(img, w, h):
    scale = max(w / img.width, h / img.height)
    img = img.resize((round(img.width * scale), round(img.height * scale)), Image.LANCZOS)
    x, y = (img.width - w) // 2, (img.height - h) // 2
    return img.crop((x, y, x + w, y + h))


def text(canvas, xy, s, f, fill=(255, 255, 255), anchor='la'):
    big = Image.new('RGBA', (canvas.size[0] * S, canvas.size[1] * S), (0, 0, 0, 0))
    ImageDraw.Draw(big).text((xy[0] * S, xy[1] * S), s, font=f, fill=fill, anchor=anchor)
    canvas.alpha_composite(big.resize(canvas.size, Image.LANCZOS))


def shadow(canvas, box, radius, blur, alpha=150):
    layer = Image.new('RGBA', canvas.size, (0, 0, 0, 0))
    x0, y0, x1, y1 = box
    ImageDraw.Draw(layer).rounded_rectangle([x0, y0 + blur // 3, x1, y1 + blur // 3], radius, fill=(0, 0, 0, alpha))
    canvas.alpha_composite(layer.filter(ImageFilter.GaussianBlur(blur)))


def rounded(img, radius):
    mask = Image.new('L', img.size, 0)
    ImageDraw.Draw(mask).rounded_rectangle([0, 0, img.width - 1, img.height - 1], radius, fill=255)
    out = img.convert('RGBA')
    out.putalpha(mask)
    return out


def gradient(w, h):
    img = Image.new('RGBA', (w, h))
    d = ImageDraw.Draw(img)
    for x in range(w):
        t = x / (w - 1) * 2
        d.line([(x, 0), (x, h)], fill=lerp(PURPLE, MAGENTA, t) if t < 1 else lerp(MAGENTA, ORANGE, t - 1))
    return img


def stroke(d, a, b, width, fill):
    """A line with round ends."""
    d.line([a, b], fill=fill, width=width)
    for x, y in (a, b):
        d.ellipse([x - width / 2, y - width / 2, x + width / 2, y + width / 2], fill=fill)


def flake(d, cx, cy, r, width, fill):
    """A six-armed snowflake with a pair of side branches on each arm."""
    for a in range(6):
        ang = math.radians(90 + a * 60)
        stroke(d, (cx, cy), (cx + r * math.cos(ang), cy - r * math.sin(ang)), width, fill)
        for at, side in ((0.5, 0.36), (0.78, 0.22)):
            bx, by = cx + r * at * math.cos(ang), cy - r * at * math.sin(ang)
            for s in (-1, 1):
                b = ang + s * math.radians(50)
                stroke(d, (bx, by), (bx + r * side * math.cos(b), by - r * side * math.sin(b)), width, fill)


parking = Image.open(docs + 'screenshots/parking-src.png').convert('RGB')
park = Image.open(docs + 'screenshots/park-src.png').convert('RGB')
cover(parking, 1280, 720).save(docs + 'snow-parking.png')
cover(park, 1280, 720).save(docs + 'snow-park.png')

# banner: the snowy car park under the sunset gradient fading out to the right, the park shot as a card
c = ImageEnhance.Brightness(cover(parking, 1280, 720)).enhance(0.85).convert('RGBA')
tint = Image.new('RGBA', c.size)
d = ImageDraw.Draw(tint)
for x in range(c.width):
    t = x / (c.width - 1)
    colour = lerp(PURPLE, MAGENTA, t * 2) if t < 0.5 else lerp(MAGENTA, ORANGE, t * 2 - 1)
    d.line([(x, 0), (x, c.height)], fill=colour + (int(240 * max(0.0, 1 - t * 1.6) + 15),))
c.alpha_composite(tint)
text(c, (80, 170), 'VI-Snow', font(BOLD, 104))
text(c, (86, 318), 'Let it snow in Leonida', font(REG, 36))
for i, line in enumerate(['The game\'s own hidden snow', 'Roads, grass and plants turn white',
                          'Rain falls as snow', 'Press F11 to turn it on']):
    y = 390 + i * 54
    ImageDraw.Draw(c).ellipse([92, y + 17, 106, y + 31], fill=(0xe6, 0xf4, 0xff))
    text(c, (122, y), line, font(REG, 30))
w = 470
card = rounded(cover(park, w, round(w * 9 / 16)), 16)
x, y = 1280 - w - 60, (720 - card.height) // 2
shadow(c, (x, y, x + w, y + card.height), 16, 30)
c.alpha_composite(card, (x, y))
c.convert('RGB').save(docs + 'banner.png')

# gallery: the key, on the gradient, with both shots
g = gradient(1280, 720)
text(g, (640, 52), 'Press F11, and Leonida turns white', font(BOLD, 52), anchor='ma')
text(g, (640, 128), 'Press it again for the sunny game you know. Nothing is kept.', font(REG, 26), anchor='ma')
for i, img in enumerate([parking, park]):
    w = 560
    m = rounded(cover(img, w, round(w * 9 / 16)), 16)
    x = 640 - w - 20 if i == 0 else 660
    shadow(g, (x, 250, x + w, 250 + m.height), 16, 26)
    g.alpha_composite(m, (x, 250))
g.convert('RGB').save(docs + 'gallery-key.png')

# icon: the gradient tile with a white snowflake
n, k = 256, 4
big = Image.new('RGBA', (n * k, n * k), (0, 0, 0, 0))
mask = Image.new('L', big.size, 0)
ImageDraw.Draw(mask).rounded_rectangle([0, 0, n * k - 1, n * k - 1], 46 * k, fill=255)
big.paste(gradient(n * k, n * k), (0, 0), mask)
flake(ImageDraw.Draw(big), n * k / 2, n * k / 2, 84 * k, 12 * k, (255, 255, 255, 255))
big.resize((n, n), Image.LANCZOS).save(docs + 'icon.png')
print('done')
