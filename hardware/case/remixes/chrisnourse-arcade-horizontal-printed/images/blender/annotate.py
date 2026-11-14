import json, sys
from PIL import Image, ImageDraw, ImageFont
D = "C:/Users/Chris/AppData/Local/Temp/claude/c54510b8960bd627/3e56fde0-6866-4ac7-b49a-3a5267a9c412/scratchpad/blender/"
OUT = D + "out/"
import os
os.makedirs(OUT, exist_ok=True)
font = ImageFont.truetype("C:/Windows/Fonts/segoeuib.ttf", 44)
# per-shot, per-(occurrence name) balloon offsets in px at 2400 wide; default applies otherwise
OFF = json.load(open(D + "offsets.json")) if os.path.exists(D + "offsets.json") else {}
def annotate(name):
    im = Image.open(D + name + ".png").convert("RGB")
    meta = json.load(open(D + name + ".json"))
    W, H = im.size
    d = ImageDraw.Draw(im)
    R = 34
    for it in meta["items"]:
        ax, ay = it["ax"] * W, it["ay"] * H
        o = OFF.get(name, {}).get(it["name"], [-70, -85])
        if o is None: continue
        ox, oy = o
        bx = min(max(ax + ox, R + 6), W - R - 6); by = min(max(ay + oy, R + 6), H - R - 6)
        d.line([(ax, ay), (bx, by)], fill=(20, 22, 26), width=4)
        d.ellipse([ax - 7, ay - 7, ax + 7, ay + 7], fill=(20, 22, 26))
        d.ellipse([bx - R, by - R, bx + R, by + R], fill=(255, 255, 255), outline=(20, 22, 26), width=5)
        t = str(it["num"]); tw, th = d.textbbox((0, 0), t, font=font)[2:]
        d.text((bx - tw / 2, by - th / 2 - 6), t, fill=(20, 22, 26), font=font)
    return im
def save(im, name, width=1800):
    w, h = im.size
    im = im.resize((width, int(h * width / w)), Image.LANCZOS)
    im.save(OUT + name + ".jpg", quality=88, optimize=True)
for n in ("exploded-front", "exploded-rear"):
    save(annotate(n), n)
for n in ("hero", "rear", "service-access"):
    save(Image.open(D + n + ".png").convert("RGB"), n)
print({f: os.path.getsize(OUT + f) for f in os.listdir(OUT)})
