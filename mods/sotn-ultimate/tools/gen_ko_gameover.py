#!/usr/bin/env python3
# SPDX-License-Identifier: AGPL-3.0-or-later
"""gen_ko_gameover.py: the Game Over voices' subtitles, drawn into the empty lower half of the GAME OVER letters' texture page (BIN/F_GO.BIN,
4bpp 256x256 at its start; rows 128..255 are all 0 in the game's file; 240..255 end up under the colours): one 256x14 strip per voice, MOD_VO_GO_SUCCUBUS first
(src/dra/game_handlers.c HandleGameOver shows the strip). Input ko_data/번역/번역_게임오버.tsv; output ko_assets/title46 (title_restore.py puts it on the disc)."""
import hashlib, io, json, os, re, subprocess, sys, tempfile
from PIL import Image, ImageDraw, ImageFont
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ko_paths import KO_WK
import ko_font_profile as FP

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../.."))
AS = ROOT + "/mods/sotn-ultimate/ko_assets/title46/"
INK, EDGE = 1, 7  # of the letters' colours: white, black


def main():
    d = bytearray(open(ROOT + "/disks/us/BIN/F_GO.BIN", "rb").read())
    assert len(d) == 0x1C000 and not any(d[0x4000:0x8000]), "F_GO.BIN is not the game's"
    f = ImageFont.truetype(FP.P["ttf"], FP.P["size"])
    rows = [l.split("\t") for l in io.open(KO_WK + "/번역/번역_게임오버.tsv", encoding="utf-8").read().split("\n")[1:] if l.strip()]
    assert len(rows) == 8
    page = Image.new("L", (256, 128), 0)
    for k, r in enumerate(rows):
        adv = [12 if "가" <= c <= "힣" else 5 for c in r[1]]
        w = sum(adv)
        assert w <= 250, (r[1], w)
        m = Image.new("1", (256, 15), 0)
        g = ImageDraw.Draw(m)
        g.fontmode = "1"
        x = (256 - w) // 2
        for c, a in zip(r[1], adv):
            g.text((x, 0), c, font=f, fill=1)
            x += a
        b = m.getbbox()
        assert b[3] - b[1] <= 12, (r[1], b)
        px = {(x, y + 1 - b[1]) for y in range(15) for x in range(256) if m.getpixel((x, y))}
        for x, y in px:
            for dx in (-1, 0, 1):
                for dy in (-1, 0, 1):
                    if (x + dx, y + dy) not in px:
                        page.putpixel((x + dx, k * 14 + y + dy), EDGE)
        for x, y in px:
            page.putpixel((x, k * 14 + y), INK)
        print(k, w, r[1])
    p = page.tobytes()
    d[0x4000:0x8000] = bytes(p[i] | p[i + 1] << 4 for i in range(0, len(p), 2))
    # the code that shows it
    ids = io.open(ROOT + "/src/dra/mod_xa_music.h", encoding="utf-8").read()
    assert int(re.search(r"#define MOD_VO_GO_SUCCUBUS (0x[0-9A-F]+)", ids)[1], 16) == 0x54D and "MOD_VO_GO_DEATH_3 0x554" in ids, "ko_gameover.s: the voices moved"
    with tempfile.TemporaryDirectory() as t:
        subprocess.run(["mipsel-linux-gnu-as", "-march=r3000", "-o", t + "/a.o", os.path.dirname(os.path.abspath(__file__)) + "/ko_gameover.s"], check=True)
        subprocess.run(["mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", t + "/a.o", t + "/a.bin"], check=True)
        c = open(t + "/a.bin", "rb").read().rstrip(b"\0")
    assert len(c) <= 0x7FC and not any(d[0x7800:0x8000])
    d[0x7800:0x7800 + len(c)] = c
    open(AS + "F_GO.BIN", "wb").write(d)
    j = json.load(open(AS + "manifest.json"))
    j["files"] = [e for e in j["files"] if e["file"] != "F_GO.BIN"] + [{"file": "F_GO.BIN", "path": ["BIN", "F_GO.BIN;1"], "size": len(d), "sha256": hashlib.sha256(d).hexdigest()}]
    json.dump(j, open(AS + "manifest.json", "w"), indent=1)
    if len(sys.argv) > 1:
        page.point(lambda v: {0: 90, INK: 255, EDGE: 0}.get(v, 0)).resize((1024, 512)).save(sys.argv[1])


main()