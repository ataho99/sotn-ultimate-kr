#!/usr/bin/env python3
# SPDX-License-Identifier: AGPL-3.0-or-later
"""gen_ko_best.py OUT: what the pause menu's Bestiary (src/bestiary/bestiary.c) needs in Korean -> OUT/best_ko.h
- the 8px cells of the enemies' and the drops' names the pack's 8px plate lacks (gen_ko_sub8.py's rule);
- a glyph bank (ko_glyph_banks.py) of the descriptions' 12px characters neither the play's nor the menu's bank has.
After gen_best_desc.py (OUT/best_desc.h) and ko_glyph_banks.py (build/us/mod/kobank)."""
import io, re, struct, sys, os
import numpy as np
from PIL import Image, ImageDraw, ImageFont
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ko_paths import KO_WK, KO_FONTS
import ko_font_profile as FP
import ko_glyph_banks as B
import gen_ko_sub8 as G

P4 = KO_WK + "/P4시험/"
TITLE = "도감"


def names():
    out = set()
    d = "src/dra/gen/us/"
    n = 0
    for f in ("enemydefs_ko.h", "enemydefs_mod_ko.h", "equipment_ko.h", "equipment_mod_ko.h", "accessories_ko.h", "accessories_mod_ko.h"):
        for s in re.findall(r'\{"((?:\\x[0-9A-Fa-f]{2})+)"', io.open(d + f, encoding="utf-8").read()):  # (a line's first string: the name)
            b = bytes.fromhex(s.replace("\\x", ""))
            if not any(0xF0 <= x <= 0xF3 for x in b):
                continue
            n += 1
            i = 0
            while b[i] != 0xFF:
                if 0xF0 <= b[i] <= 0xF3:
                    out.add(b[i] << 8 | b[i + 1])
                    i += 2
                else:
                    if b[i]:  # (the menu font's: its space is 0)
                        out.add(b[i] + 0x20)
                    i += 1
    assert n > 200, n
    return out


def main():
    od = sys.argv[1]
    mp = G.rd(P4 + FP.P["map_name"])
    ch = {v: k for k, v in mp.items()}
    pl = open(P4 + "ko_8p_block_250.bin", "rb").read()
    n = struct.unpack("<H", pl[:2])[0]
    plate = set(struct.unpack("<%dH" % n, pl[2:2 + 2 * n]))
    v11b = open(G.V11B, "rb").read()
    v11 = {q[0]: int(q[2]) for q in (l.rstrip("\n").split("\t") for l in io.open(G.V11M, encoding="utf-8")) if len(q) >= 3 and len(q[0]) == 1 and q[1].startswith("0x")}
    g7 = ImageFont.truetype(KO_FONTS + "/Galmuri/v2.40.4/Galmuri-v2.40.4/Galmuri7.ttf", 8)

    def cell(c):
        if c in v11:
            k = v11[c]
            a = np.unpackbits(np.frombuffer(v11b[k * 30:k * 30 + 30], dtype=np.uint8)).reshape(15, 16)
        else:
            im = Image.new("1", (16, 16), 0)
            d = ImageDraw.Draw(im)
            d.fontmode = "1"
            d.text((0, 0), c, font=g7, fill=1)
            a = np.array(im, dtype=np.uint8)
        r = np.where(a.any(axis=1))[0]
        assert len(r) and r.max() - r.min() < 8, c
        return np.packbits(a[r.min():r.min() + 8, 0:8], axis=1).reshape(8).tobytes()
    aux = sorted((names() | {mp[c] for c in TITLE}) - plate)
    # the descriptions
    t = io.open(od + "/best_desc.h", encoding="utf-8").read()
    d = bytes(int(x, 0) for x in re.findall(r"0x[0-9A-Fa-f]+|\d+", re.search(r"g_BestTxt\[[^\]]*\] = \{(.*?)\}", t, re.S)[1]))
    use, i = set(), 0
    while i < len(d):
        if d[i] >= 0x80:
            use.add(d[i] << 8 | d[i + 1])
            i += 2
        else:
            i += 1

    def bank(p):
        b = open("build/us/mod/kobank/" + p, "rb").read()
        return set(struct.unpack_from("<%dH" % struct.unpack_from("<H", b, 2)[0], b, 4))
    miss = {c for c in use if 0xF000 <= c <= 0xF3FF} - bank("play.bin") - bank("menu.bin") - bank("common.bin")
    raw = open(P4 + "ko_glyph_ext_v14j.bin", "rb").read() + open(P4 + FP.P["blk_name"], "rb").read()
    cells = b"".join(B.C16.enc16(B.C16.dec23(raw[k * 23:k * 23 + 23])) for k in range(len(raw) // 23))
    bk = bytes(8) + B.bank(miss, cells)  # (8 bytes: bestiary.c BestLoad)
    bk += b"\0" * (-len(bk) % 2)
    o = "// gen_ko_best.py (do not edit)\n"
    o += "static const u16 g_BestAuxCode[%d] = {%s};\n" % (len(aux), ", ".join("0x%04X" % c for c in aux))
    o += "static const u8 g_BestAuxCell[%d] = {%s};\n" % (len(aux) * 8, ", ".join(str(x) for c in aux for x in cell(ch.get(c) or chr(c))))
    o += 'const u16 g_BestBank[%d] __attribute__((section(".bank"))) = {%s};\n' % (len(bk) // 2, ", ".join("0x%04X" % x for x in struct.unpack("<%dH" % (len(bk) // 2), bk)))
    o += 'static const char g_BestKoName[] = "%s\\xFF";\n' % "".join("\\x%02X\\x%02X" % (mp[c] >> 8, mp[c] & 255) for c in TITLE)
    io.open(od + "/best_ko.h", "w", encoding="utf-8", newline="\n").write(o)
    print("bestiary, Korean: %d name cells %s, a bank of %d characters %s, %d B" % (len(aux), "".join(ch.get(c) or chr(c) for c in aux), len(miss), "".join(ch[c] for c in sorted(miss)), len(bk)))


main()