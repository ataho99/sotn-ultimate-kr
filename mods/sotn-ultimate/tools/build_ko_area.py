#!/usr/bin/env python3
# SPDX-License-Identifier: AGPL-3.0-or-later
"""build_ko_area.py: the Korean build's resident pack (mod/korean.h KO_AREA_*), MOD_LANG_AREA_LEN bytes that 1.6 reads at boot into
MOD_LANG_AREA -> the end of build/us/ULTIMATE.BIN (build_resident.sh makes the file, that part empty).
Its pieces: the tables, the pickup window's code (linked here), the 8px glyphs, the item names, the glyph bank of play
(ko_glyph_banks.py), the code of build_newarea.sh, the Sound Mode texts. --check: the file still holds it."""
import json, os, re, struct, subprocess, sys

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../.."))
sys.path.insert(0, "mods/sotn-ultimate/tools")
from ko_paths import KO_WK

OUT = "build/us/mod/koarea"
os.makedirs(OUT, exist_ok=True)
H = open("mods/sotn-ultimate/include/mod/korean.h", encoding="utf-8").read()
G = open("mods/sotn-ultimate/include/game_mod.h", encoding="utf-8").read()
A = {n: int(v, 16) for n, v in re.findall(r"#define KO_AREA_(\w+) (0x[0-9A-Fa-f]+)", H)}
val = lambda n, t=G: int(re.search(r"#define %s (0x[0-9A-Fa-f]+)" % n, t)[1], 16)
BASE, LEN = val("MOD_LANG_AREA"), val("MOD_LANG_AREA_LEN")
assert A["BASE"] == BASE


def rd(p):
    return open(p, "rb").read()


def sh(c):
    subprocess.run(["bash", "-euo", "pipefail", "-c", c], check=True)


def syms(e):
    return {p[2]: int(p[0], 16) for p in (l.split() for l in subprocess.run(
        ["mipsel-linux-gnu-nm", e], capture_output=True, text=True, check=True).stdout.splitlines()) if len(p) == 3}


def popup():
    """eq_pop.c, eq_popt.c at their fixed places"""
    for t in ("eq_pop", "eq_popt"):
        sh("""VERSION=us mipsel-linux-gnu-cpp -Iinclude -Iinclude/psxsdk -Isrc/dra -lang-c -undef -Wall -fno-builtin -Dmips -D__GNUC__=2 \\
-D__OPTIMIZE__ -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D_LANGUAGE_C -DLANGUAGE_C -DNO_LOGS \\
-DHACKS -DUSE_INCLUDE_ASM -D_internal_version_us -DSOTN_STR -DMOD_KO -DMOD_KO_EQUIP mods/sotn-ultimate/src/pause_menu/%s.c 2>/dev/null |
tools/sotn_str/target/release/sotn_str process --sjis | bin/cc1-psx-26 -G0 -w -funsigned-char -fpeephole -ffunction-cse \\
-fpcc-struct-return -fcommon -fverbose-asm -msoft-float -g -quiet -mcpu=3000 -fgnu-linker -mgas -gcoff -O2 | bin/cmaspsx 2.34 |
mipsel-linux-gnu-as -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -O1 -G0 -o %s/%s.o""" % (t, OUT, t))
    dra, own = syms("build/us/dra.elf"), {"KO_PopGlyph", "KO_PopupText"}
    und = {l.split()[1] for t in ("eq_pop", "eq_popt") for l in subprocess.run(
        ["mipsel-linux-gnu-nm", "-u", "%s/%s.o" % (OUT, t)], capture_output=True, text=True, check=True).stdout.splitlines()} - own
    main = dict(re.findall(r"^(\w+) = (0x[0-9A-Fa-f]+);", open("config/symbols.us.txt").read(), re.M))
    with open(OUT + "/pop.ld", "w") as f:
        f.write("SECTIONS {\n .g 0x%X : SUBALIGN(4) { %s/eq_pop.o(.text) }\n .t 0x%X : SUBALIGN(4) { %s/eq_popt.o(.text) }\n" % (A["POPGLYPH"], OUT, A["POPTEXT"], OUT))
        f.write(" .rest : { *(.rodata*) *(.rdata) *(.data) *(.sdata) *(.bss) *(.sbss) *(COMMON) }\n /DISCARD/ : { *(.reginfo) *(.pdr) *(.mdebug*) *(.comment) *(.gnu*) *(.MIPS*) }\n}\n")
        for s in sorted(und):
            f.write("%s = 0x%X;\n" % (s, dra[s] if s in dra else int(main[s], 16)))
    sh("mipsel-linux-gnu-ld -nostdlib --no-check-sections -T %s/pop.ld -o %s/pop.elf %s/eq_pop.o %s/eq_popt.o" % ((OUT,) * 4))
    m = re.search(r"\.rest\s+([0-9a-f]+)", subprocess.run(["mipsel-linux-gnu-objdump", "-h", OUT + "/pop.elf"], capture_output=True, text=True).stdout)
    assert not m or int(m[1], 16) == 0, "the pickup window has data"
    e = syms(OUT + "/pop.elf")
    assert e["KO_PopGlyph"] & 0xFFFFFFFF == A["POPGLYPH"] and e["KO_PopupText"] & 0xFFFFFFFF == A["POPTEXT"]
    out = []
    for s in ".g", ".t":
        sh("mipsel-linux-gnu-objcopy -O binary -j %s %s/pop.elf %s/pop%s.bin" % (s, OUT, OUT, s))
        out.append(rd("%s/pop%s.bin" % (OUT, s)))
    return out


def maptop():
    """SEL, bigger than the retail one, runs over the top of the castle map blueprint (0x801E0000), and so do the movies it
    plays: that top again, 'R1', u16 length, (count, value) pairs"""
    n = (syms("build/us/stsel.elf")["stsel_BSS_END"] & 0xFFFFFFFF) - 0x801E0000
    b = rd("build/us/F_MAP.BIN")[:n]
    assert 0 < n <= 0x4000 and len(b) == n, n
    out, i = bytearray(b"R1" + struct.pack("<H", n)), 0
    while i < n:
        k = 1
        while i + k < n and b[i + k] == b[i] and k < 255:
            k += 1
        out += bytes([k, b[i]])
        i += k
    return bytes(out)


def main():
    p4 = KO_WK + "/P4시험/"
    e = syms("build/us/mod/newarea/newarea.elf")
    g, t = popup()
    parts = [("머리", A["BASE"], struct.pack("<8I", int(re.search(r"MOD_NEWAREA_MAGIC (0x\w+)", H)[1], 16), 2, e["AreaTick"] & 0xFFFFFFFF, 0, 0, e["SubCmd"] & 0xFFFFFFFF, 0, 0)),
             ("영문 번호표", A["ENGTAB"], rd(p4 + "ko_engtab_253.bin")), ("한 바이트 표", A["PROMO"], rd(p4 + "ko_promo_tbl.bin")),
             ("글자 너비", A["ADV"], rd(p4 + "ko_font8_adv.bin")), ("안내 창 글", A["FIELD"], rd(p4 + "ko_field.bin")),
             ("스테이지 글자판 자리", A["BANKTBL"], rd("build/us/mod/kobank/tbl.bin")), ("워프 상태", A["WARP"], bytes(20)),
             ("줍는 창 글자", A["POPGLYPH"], g), ("줍는 창", A["POPTEXT"], t), ("8px 글자판", A["8P"], rd(p4 + __import__("ko_font_profile").PLATE)),
             ("물건 이름", A["NAMES"], rd("src/dra/gen/us/ko_jp_bundle.bin")), ("놀 때 글자판", A["PLAY"], rd("build/us/mod/kobank/play.bin")),
             ("조작 · 자막 코드", A["CODE"], rd("build/us/mod/newarea/code.bin")),
             ("구역마다 누른 메뉴 자리", A["MENUTBL"], rd("build/us/mod/kobank/menutbl.bin")), ("새 메뉴 말", A["OPT"], rd(p4 + "ko_opt_txt.bin")), ("지도 꼬리", A["MAPTOP"], maptop())]
    snd = sorted((int(a, 16), bytes.fromhex(h)) for a, h in json.load(open("src/dra/gen/us/ko_sound_arc.json"))["patches"])
    s = bytearray(max(a + len(b) for a, b in snd) - A["SOUND"])
    for a, b in snd:
        s[a - A["SOUND"]:a - A["SOUND"] + len(b)] = b
    parts.append(("소리 고르기 글", A["SOUND"], bytes(s)))
    img, bad = bytearray(LEN), 0
    for k, (n, a, d) in enumerate(parts):
        end = parts[k + 1][1] if k + 1 < len(parts) else A["END"]
        room = end - a
        print("area: 0x%X %5d of %5d  %s%s" % (a, len(d), room, n, "" if len(d) <= room else "  ★넘침 %d" % (len(d) - room)))
        bad += len(d) > room
        img[a - BASE:a - BASE + len(d)] = d
    if bad:
        sys.exit("FAIL area: %d pieces do not fit" % bad)
    w = struct.unpack_from("<2I", img)
    assert w[0] != val("MOD_JP_TEXT_MAGIC") and w[1] != val("MOD_PTBR_MAGIC") and not any(img[-8:]), "the area's markers"
    print("area: %d of %d bytes used" % (sum(len(d) for _, _, d in parts), LEN))
    f = bytearray(rd("build/us/ULTIMATE.BIN"))
    off = len(f) - LEN
    assert off == 0xC800, hex(off)
    R = open("mods/sotn-ultimate/include/mod/resident.h", encoding="utf-8").read()
    hi, hmax = len(rd("build/us/mod/resident/resident_hi.bin")), val("MOD_RES_HI_MAX", R)
    print("area: the menu (Alucard's, packed) is in the stages' files: in 0 pieces here")
    top = BASE + LEN + hi
    if top > 0x801FC88C:  # (10 KB kept free under 1.5's stack in play, 0x801FF0E0)
        sys.exit("FAIL area: the resident ends at 0x%X, past 0x801FC88C" % top)
    print("area: the resident ends at 0x%X, %d under MOD_RES_HI_MAX, %d under 0x801FD708 (the deepest stack measured in v1.5)" % (top, BASE + LEN + hmax - top, 0x801FD708 - top))
    assert not any(img[-8:]), "the area's markers"
    open(OUT + "/area.bin", "wb").write(img)
    if sys.argv[1:] == ["--check"]:
        if f[off:] != img:
            sys.exit("FAIL area: ULTIMATE.BIN does not hold it")
        print("OK   area: ULTIMATE.BIN holds it")
        return
    # (gen_jp_retrans.py left 1.6's own subtitles of the missing lines there, English: the Korean ones are the pack's)
    f[off:] = img
    open("build/us/ULTIMATE.BIN", "wb").write(f)


main()
