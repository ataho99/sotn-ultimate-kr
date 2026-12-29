#!/usr/bin/env python3
# SPDX-License-Identifier: AGPL-3.0-or-later
"""gen_ko_voice.py: the voices (XA) no text box or familiar table shows -> src/easy/ko_voice_str.h (src/easy/ko_voice.c, in the resident)
Input : ko_data/번역/번역_음성자막.tsv: voice id hex, who (0 a fixed spot, 4 the familiar), seconds, Korean text. A long text is shown in pages of
one or two rows, each for its share of the time. The 8px cells the plate and sub_str.h lack come along (gen_ko_sub8.py's rule)."""
import io, os, re, struct, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ko_paths import KO_WK, KO_FONTS
import ko_font_profile as FP
import gen_ko_sub8 as G

P4 = KO_WK + "/P4시험/"
ROW = {0: 21, 4: 16}


def main():
    root = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../.."))
    mp = G.rd(P4 + FP.P["map_name"])
    plate = open(P4 + "ko_8p_block_250.bin", "rb").read()
    n = struct.unpack("<H", plate[:2])[0]
    have = set(struct.unpack("<%dH" % n, plate[2:2 + 2 * n]))
    sub = io.open(root + "/mods/sotn-ultimate/src/easy/sub_str.h", encoding="utf-8").read()
    have |= {int(x, 16) for x in re.findall(r"0x([0-9A-F]+)", re.search(r"g_KoSub8AuxCode\[\d+\] = \{([^}]*)\}", sub)[1])}
    v11b = open(G.V11B, "rb").read()
    v11 = {q[0]: int(q[2]) for q in (l.rstrip("\n").split("\t") for l in io.open(G.V11M, encoding="utf-8")) if len(q) >= 3 and len(q[0]) == 1 and q[1].startswith("0x")}
    g7 = ImageFont.truetype(KO_FONTS + "/Galmuri/v2.40.4/Galmuri-v2.40.4/Galmuri7.ttf", 8)

    def cell(ch):
        if ch in v11:
            k = v11[ch]
            a = np.unpackbits(np.frombuffer(v11b[k * 30:k * 30 + 30], dtype=np.uint8)).reshape(15, 16)
        else:
            im = Image.new("1", (16, 16), 0)
            d = ImageDraw.Draw(im)
            d.fontmode = "1"
            d.text((0, 0), ch, font=g7, fill=1)
            a = np.array(im, dtype=np.uint8)
        r = np.where(a.any(axis=1))[0]
        assert len(r) and r.max() - r.min() < 8, ch
        return np.packbits(a[r.min():r.min() + 8, 0:8], axis=1).reshape(8).tobytes()
    aux, synth = {}, {}

    def enc(t):
        b = bytearray()
        for ch in t:
            if G.is_h(ch):
                c = mp.get(ch) or synth.setdefault(ch, 0xF03F - len(synth))
                if ch in synth:
                    assert c not in mp.values() and c not in have, (ch, hex(c))
                b += bytes([c >> 8, c & 255])
                if c not in have:
                    aux[c] = cell(ch)
            else:
                assert ch in " ,.!?", ch
                b.append(ord(ch))
        return bytes(b) + b"\0"

    def rows(t, m):
        """t -> pages of one or two rows of at most m cells"""
        out, cur = [], ""
        for w in t.split(" "):
            if len(cur) + 1 + len(w) > m and cur:
                out.append(cur)
                cur = w
            else:
                cur = (cur + " " + w).strip()
        out.append(cur)
        return out

    def pages(t, m):
        # sentences first: a page ends at a sentence's end when both sides are long enough
        ss, p = re.findall(r"[^.!?]+[.!?]*…?[.!?]*", t), []
        for s in (x.strip() for x in ss):
            if p and len(rows(p[-1] + " " + s, m)) <= 2:
                p[-1] += " " + s
            else:
                p.append(s)
        q = []
        for s in p:
            r = rows(s, m)
            if len(r) == 2:  # (balanced)
                w = s.split(" ")
                r = min(([" ".join(w[:i]), " ".join(w[i:])] for i in range(1, len(w)) if max(len(" ".join(w[:i])), len(" ".join(w[i:]))) <= m), key=lambda x: abs(len(x[0]) - len(x[1])))
            for i in range(0, len(r), 2):
                q.append((r[i], r[i + 1] if i + 1 < len(r) else ""))
        return q
    L, tot = [], 0
    for l in io.open(KO_WK + "/번역/번역_음성자막.tsv", encoding="utf-8").read().split("\n")[1:]:
        if not l.strip():
            continue
        vid, who, sec, text = l.split("\t")[:4]
        who = int(who)
        pg = pages(text, ROW[who])
        fr, all_ = int(float(sec) * 60) + 12, sum(len(a) + len(b) for a, b in pg)
        for k, (a, b) in enumerate(pg):
            assert len(a) <= 23 and len(b) <= 23, (a, b)
            f = max(40, fr * (len(a) + len(b)) // all_) // 4
            assert f < 256, (vid, f)
            v = int(vid, 16)
            r = bytes([v & 255, v >> 8 | (64 if who else 0) | (128 if k + 1 < len(pg) else 0), f]) + enc(a) + enc(b)
            L.append("%s, // %s %s%s" % (", ".join(str(x) for x in r), vid, a, " / " + b if b else ""))
            tot += len(r)
            print("%s %s %s / %s" % (vid, k, a, b))
    C = sorted(aux)
    o = "// gen_ko_voice.py: the voices' subtitles (do not edit)\nstatic const u8 g_KoVoLines[%d] = {\n    %s\n};\n" % (tot, "\n    ".join(L))
    o += "#define KO_VO_NAUX %d\nstatic const u16 g_KoVoCode[%d] = {%s};\n" % (len(C), max(1, len(C)), ", ".join("0x%04X" % c for c in C) or "0")
    o += "static const u8 g_KoVoCell[%d] = {%s};\n" % (max(1, len(C) * 8), ", ".join(str(x) for c in C for x in aux[c]) or "0")
    io.open(root + "/mods/sotn-ultimate/src/easy/ko_voice_str.h", "w", encoding="utf-8", newline="\n").write(o)
    print("voice lines: %d pages, %d cells of their own, not in the 12px font: %s" % (len(L), len(C), "".join(synth) or "none"))


main()