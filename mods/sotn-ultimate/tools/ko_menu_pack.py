#!/usr/bin/env python3
# SPDX-License-Identifier: AGPL-3.0-or-later
"""ko_menu_pack.py: Alucard's pause menu (build_komenu.sh --alu), packed (ko_lz.c), for the stages' files (ko_glyph_banks.py puts it
there; src/pause_menu/exit.c ModKoMenuCopy unpacks it): its head (mod/korean.h ModKoMenuTbl) and one or two pieces."""
import os, re, struct, subprocess

SRC = "build/us/mod/komenu/alucard_stage.bin"
OUT = "build/us/mod/kobank"
HEAD = 36  # sizeof(ModKoMenuTbl)
ROOM = 6656  # kept for it in each stage: the head, the packed bytes
PIX_ROOM = 0x6000  # g_Pix[1..3]
H = open("mods/sotn-ultimate/include/mod/korean.h", encoding="utf-8").read()
MAGIC = int(re.search(r"MOD_KOSTAGE_MAGIC (0x\w+)", H)[1], 16)
BASE = 0x80180000


def pack():
    """(the menu's size in g_Pix[1..3], the packed bytes)"""
    b = open(SRC, "rb").read()
    m, c, k = struct.unpack_from("<IHH", b)
    assert m == MAGIC and len(b) == 8 + c + k
    kit = int(re.search(r"#define MOD_KIT_OFF (0x\w+)", H)[1], 16)
    assert c <= kit
    open(OUT + "/menu_img.bin", "wb").write(b[8:8 + c].ljust(kit, b"\0") + b[8 + c:])
    subprocess.run(["cc", "-O2", "-o", OUT + "/ko_lz", "mods/sotn-ultimate/tools/ko_lz.c"], check=True)
    subprocess.run([OUT + "/ko_lz", OUT + "/menu_img.bin", OUT + "/menu_lz.bin", str(PIX_ROOM)], check=True, stdout=subprocess.DEVNULL)
    lz = open(OUT + "/menu_lz.bin", "rb").read()
    assert len(lz) % 4 == 0 and HEAD + len(lz) <= ROOM, "the packed menu: %d B, ROOM %d" % (len(lz), ROOM)
    return kit + k, lz


def blocks(stage, places, size, lz):
    """what goes where: [(address, bytes)]. places: [(address, length)], the head at the first one's start"""
    e, out, got = [], [], 0
    for i, (a, n) in enumerate(places):
        assert a % 8 == 0, hex(a)
        s = a + (HEAD if i == 0 else 0)
        z = min((a + n - s) & ~3, len(lz) - got)
        if z > 0:
            e.append((s, z))
            out.append((s, lz[got:got + z]))
            got += z
    assert got == len(lz) and 1 <= len(e) <= 2, "stage 0x%X: no room for the menu (%d of %d)" % (stage, got, len(lz))
    t = struct.pack("<I4HI", MAGIC, stage, len(e), len(lz), size, sum(struct.unpack("<%dI" % (len(lz) // 4), lz)) & 0xFFFFFFFF)
    t += b"".join(struct.pack("<2I", *x) for x in (e + [(0, 0)])[:2]) + struct.pack("<I", MAGIC)
    assert len(t) == HEAD
    return [(places[0][0], t + out[0][1])] + out[1:]


def tails(d):
    """the save rooms' tile tables (4 x 4,096 bytes) use their first few tiles only; the rest is zeros that no room's layout asks for.
    Every layout of the stage is read again for it at each build: [(address, length)], none when anything is not as expected"""
    L = min(len(d), 0x60000)
    u = lambda a: struct.unpack_from("<I", d, a - BASE)[0]
    ok = lambda a: BASE <= a < BASE + L
    best = (1, set())
    for h in struct.unpack_from("<16I", d, 0):  # (the room table: pairs of layers)
        k, s = 0, set()
        while ok(h) and ok(h + 8 * k + 7):
            f = struct.unpack_from("<2I", d, h + 8 * k - BASE)
            if not all(ok(q) and ok(q + 15) and q % 4 == 0 and (not u(q) or ok(u(q)) and ok(u(q + 4))) for q in f):
                break
            s |= set(f)
            k += 1
        if k > best[0]:
            best = (k, s)
    use = {}
    for q in best[1]:
        t, td, r = u(q), u(q + 4), u(q + 8)
        if not t:
            continue
        n = ((r >> 12 & 63) - (r & 63) + 1) * ((r >> 18 & 63) - (r >> 6 & 63) + 1) * 256
        if n <= 0 or t - BASE + 2 * n > L:
            return []
        m = max(x & 0xFFF for x in struct.unpack_from("<%dH" % n, d, t - BASE))
        for a in struct.unpack_from("<4I", d, td - BASE):
            use[a] = max(use.get(a, 0), m)
    out = []
    for a, m in sorted(use.items()):
        s, e = (a + m + 1 + 7) & ~7, a + 4096
        if m < 64 and e - s >= 4000 and a + 4096 <= BASE + L and not any(x in range(a + 1, e) for x in use) and not any(d[s - BASE:e - BASE]):
            out.append((s, e - s))
    return out
