#!/usr/bin/env python3
"""ko_glyph_banks.py: the 12px Hangul glyphs in banks (src/dra/66590.c KoCell): PLAY (any screen of play: item / enemy / relic names, the dialogue's
1-byte characters, Latin and signs), MENU (the pause menu's only) and one per stage (its own dialogue, signs, shop), after the stage's file.
Nothing is listed by hand: the codes come from the generated string headers, the menu's sources and the built overlays.
What the title's screens (SEL) do not use of PLAY is COMMON: the same bank in every stage's file, after its menu or in its tile tables' ends; the
4 bytes before a stage's bank give its place.
-> build/us/mod/kobank/play.bin, common.bin, menu.bin, tbl.bin, stage/<BIN>.bin, banks.json. Stops when a stage's bank does not fit under 0x801E0000.
--apply: puts the banks (and the song subtitles, build_ko_song.sh) into the built stage files; --check: they are there.
orig.json keeps each stage file's own length, so that a second run does not take an earlier bank for the stage's."""
import collections, glob, hashlib, json, os, re, struct, subprocess, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../.."))
os.chdir(ROOT)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ko_glyph_cell16 as C16
import ko_font_profile as FP
from ko_paths import KO_WK
import ko_menu_pack as MP

OUT = "build/us/mod/kobank"
CMAGIC = 0x434B  # (only a mark for the eye: 66590.c KoCell reads the place after it)
SONG_ROOM = 5632  # a song's (build_ko_song.sh)
TOP = 0x801E0000  # the map blueprint
HEX = re.compile(r"\\x(F[0-3])\\x([0-9A-Fa-f]{2})", re.I)
STR = r'"(?:[^"\\]|\\.)*"'
LO, HI = 0xF000, 0xF3FD  # (the block begins at 0xF040; ko_glyph_ext_*.bin has the cells of 0xF000..0xF03F)


def rd(p):
    return open(p, encoding="utf-8", errors="replace").read()


def codes(s):
    s = re.sub(r'"\s*"', "", s)  # ("\\xF1" "\\xCD": one text in pieces; an array's texts have a comma between)
    return {x for x in (int(a + b, 16) for a, b in HEX.findall(s)) if LO <= x <= HI}


def bin_codes(d):
    out = set()
    for m in re.finditer(rb"(?:[\xF0-\xF3][\x00-\xFF]|[\x20-\x7E]){3,}", d):
        x, i, c = m[0], 0, []
        while i < len(x) - 1:
            if 0xF0 <= x[i] <= 0xF3:
                c.append(x[i] << 8 | x[i + 1])
                i += 2
            else:
                i += 1
        c = [k for k in c if LO <= k <= HI]
        if len(set(c)) >= 3:
            out |= set(c)
    return out


def src_codes(*pats):
    """the Hangul written in these sources"""
    out = set()
    for p in pats:
        for f in glob.glob(p):
            out |= codes(rd(f))
    # (byte arrays too: st0/prologue_scroll_ko.h)
    for p in pats:
        for f in glob.glob(p):
            if "_ko" in f:
                out |= {x for x in (int(a + b, 16) for a, b in re.findall(r"0x(F[0-3]),\s*0x([0-9A-F]{2})", rd(f))) if LO <= x <= HI}
    return out


def script(mp):
    """the dialogue table's lines as the overlays hold them: (bytes, the codes that are not its 1-byte characters). bin_codes
    misses most of them: a rare character stands alone between 1-byte ones"""
    import gen_ko_splice as G
    m2 = G.load_map()
    out = []
    for l in open(G.TSV, encoding="utf-8").read().split("\n")[1:]:
        for c in l.split("\t")[1:]:
            for seg in re.split(r"[/|]", c):
                seg = seg.strip()
                if not any("가" <= x <= "힣" for x in seg):
                    continue
                need = {mp[x] for x in seg if x in mp and x not in G.PROMO}
                try:
                    b = bytes(G.enc(seg, m2))
                except Exception:
                    continue
                if need and len(b) >= 2:
                    out.append((b, need))
    assert len(out) > 300, len(out)
    return out


BEST = "잎창쌍례굴육련훈겨쫓좋녀젊몸"  # the enemies' descriptions in ARC_F2 and a sheet title, not in the menu's bank


def unread():
    """stops when a source has Hangul bytes and codes() reads none of them (a text in a form it does not know: its characters
    would be boxes on the screen, and nothing else would say so)"""
    bad = []
    for f in glob.glob("src/dra/gen/us/*.h") + glob.glob("src/dra/*.[ch]") + glob.glob("src/st/**/*.[ch]", recursive=True) + glob.glob(
            "src/boss/**/*.[ch]", recursive=True) + glob.glob("mods/sotn-ultimate/src/pause_menu/*.[ch]") + glob.glob("mods/sotn-ultimate/src/main_menu/*.[ch]"):
        s = rd(f)
        n = len(re.findall(r"\\xF[0-3]", s, re.I))
        if n >= 4 and not codes(s):
            bad.append("%s (%d)" % (f, n))
    if bad:
        sys.exit("FAIL glyph banks: texts it cannot read: " + ", ".join(bad))


def load_map():
    mp = {}
    for l in open(KO_WK + "/P4시험/" + FP.P["map_name"], encoding="utf-8"):
        p = l.rstrip("\n").split("\t")
        if len(p) > 1 and len(p[0]) == 1 and p[1].startswith("0x"):
            mp[p[0]] = int(p[1], 16)
    return mp


def sets(mp):
    names, desc = set(), set()
    for f in ("equipment_mod_ko", "equipment_ko", "accessories_mod_ko", "accessories_ko", "enemydefs_mod_ko", "enemydefs_ko"):
        for m in re.finditer(r"\{\s*((?:" + STR + r"\s*)+)(?:,\s*((?:" + STR + r"\s*)+))?", rd("src/dra/gen/us/%s.h" % f)):
            names |= codes(m[1])
            desc |= codes(m[2] or "")
    for l in rd("src/dra/gen/us/ko_relic_str.h").splitlines():
        (names if "NAME" in l else desc).update(codes(l))
    promo = set()
    for l in open(KO_WK + "/P4시험/ko_promo_map.tsv", encoding="utf-8"):
        p = l.rstrip("\n").split("\t")
        if len(p) >= 3 and p[0] in mp:
            promo.add(mp[p[0]])
    signs = {c for k, c in mp.items() if not "가" <= k <= "힣"} | {0xF1A0}
    eng = {c for c in struct.unpack("<94H", open(KO_WK + "/P4시험/ko_engtab_253.bin", "rb").read()) if c}  # the ASCII characters' cells
    play = names | promo | signs | eng
    menu = set(desc)
    # (common(): the equipment texts the pattern above does not see, the memory card's messages, the pickup's word, the
    # Bestiary's descriptions: in every stage's bank, which has the room)
    for f in glob.glob("src/dra/*.c") + glob.glob("src/dra/gen/us/ko_*.h") + ["src/config_us.h"] + glob.glob("mods/sotn-ultimate/src/pause_menu/*.[ch]") + ["mods/sotn-ultimate/include/mod/resident.h"]:
        menu |= codes(rd(f))
    return play, menu - play


def title(mp, play):
    """what of play stays in the resident pack: the screens without a stage's file (SEL: its overlay and sources, the sound mode, the card's
    messages), the dialogue's 1-byte characters, Latin and signs"""
    n = "SEL"
    d = open("build/us/%s.BIN" % n, "rb").read()
    a, room = sel_bank()
    c = bin_codes(d[:a] + bytes(room) + d[a + room:]) | src_codes("src/st/sel/*.[ch]", "mods/sotn-ultimate/src/main_menu/*.[ch]")
    c |= bin_codes(b"\0".join(bytes.fromhex(h) for _, h in json.load(open("src/dra/gen/us/ko_sound_arc.json"))["patches"]))
    c |= codes(rd("src/dra/gen/us/ko_save_str.h"))
    for b, q in script(mp):
        if b in d:
            c |= q
    for l in open(KO_WK + "/P4시험/ko_promo_map.tsv", encoding="utf-8"):
        p = l.rstrip("\n").split("\t")
        if len(p) >= 3 and p[0] in mp:
            c.add(mp[p[0]])
    c |= {v for k, v in mp.items() if not "가" <= k <= "힣"} | {0xF1A0}
    c |= {x for x in struct.unpack("<94H", open(KO_WK + "/P4시험/ko_engtab_253.bin", "rb").read()) if x}
    return c & play


def common(mp, play, menu):
    c = src_codes("src/st/*.h")
    c |= src_codes(*["src/dra/gen/us/%s.h" % f for f in ("equipment_mod_ko", "equipment_ko", "accessories_mod_ko", "accessories_ko", "enemydefs_mod_ko", "enemydefs_ko")])
    # the item names of the resident pack (gen_ko_equip.py)
    c |= {x[0] << 8 | x[1] for x in re.findall(rb"[\xF0-\xF3][\x00-\xFF]", open("src/dra/gen/us/ko_jp_bundle.bin", "rb").read())} & set(mp.values())
    return (c | {mp[x] for x in BEST}) - play - menu


ENDS = {}


def orig(p, known):
    """a stage file without what --apply put after it"""
    d = open(p, "rb").read()
    n = os.path.basename(p)[:-4]
    if n == "CENP":  # (CENP.BIN: her sound banks are at 0x60000; ours are in the gap before them, empty in the built file)
        if not ENDS:
            ENDS.update(ends())
        z = (ENDS[n] - 0x80180000 + 7) & ~7
        d = d[:z] + bytes(0x60000 - z) + d[0x60000:]
    k = known.get(n)
    if k and len(d) >= k[0]:
        c = bytearray(d[:k[0]])
        for a, z in k[2:]:  # (Alucard's packed menu in the tile tables' ends)
            c[a:a + z] = bytes(z)
        if hashlib.sha1(c).hexdigest() == k[1]:
            return bytes(c)
    known[n] = [len(d), hashlib.sha1(d).hexdigest()]
    return d


def sel_bank():
    """where SEL's own bank is: its offset in SEL.BIN, its room"""
    for l in subprocess.run(["mipsel-linux-gnu-nm", "build/us/stsel.elf"], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) == 3 and p[2] == "g_KoSelBank":
            room = int(re.search(r"#define KO_SEL_BANK (\d+)", rd("mods/sotn-ultimate/include/mod/korean.h"))[1])
            a = int(p[0], 16) - 0x80180000
            return (a + 7) & ~7, room - 4  # (the array is 4-aligned, the table counts in 8s)
    sys.exit("ko_glyph_banks: g_KoSelBank is not in stsel.elf")


TAILS = {"RBO6": "kneel", "NO3": "jewel", "NP3": "jewel", "RNO3": "jewel"}  # (a stage's own code there: build_ko_song.sh)


def song_stages():
    """the stages where a song can play: a chair (the faerie / the sprite sings), the library's sound test"""
    out = {os.path.basename(os.path.dirname(f)).upper() for f in glob.glob("src/st/*/e_chair.c") + glob.glob("src/boss/*/e_chair.c")}
    assert "LIB" in out and len(out) >= 4, out
    return out


def apply(check):
    info = json.load(open(OUT + "/banks.json"))
    known = json.load(open(OUT + "/orig.json"))
    menu = MP.pack()
    done = 0
    for n, v in info["stage"].items():
        p = "build/us/%s.BIN" % n
        d = open(p, "rb").read()
        b = open(OUT + "/stage/%s.bin" % n, "rb").read()
        at = int(v["at"], 16) - 0x80180000
        if "song" in v:
            b = b.ljust(int(v["song"], 16) - 0x80180000 - at, b"\0") + open(OUT + "/song/%s.bin" % n, "rb").read()
        parts = [(at, b)]
        if "far" in v:
            parts.append((int(v["far"], 16) - 0x80180000, open(OUT + "/song/%s_far.bin" % n, "rb").read()))
        if v.get("common"):
            c = int(v["common"], 16) - 0x80180000
            parts += [(at - 4, struct.pack("<HH", CMAGIC, c // 8)), (c, open(OUT + "/common.bin", "rb").read())]
        if v.get("menu"):
            parts += [(a - 0x80180000, x) for a, x in MP.blocks(v["id"], v["menu"], *menu)]
            if any(at <= a < at + len(b) for a, _ in parts[1:]):
                sys.exit("FAIL glyph banks: %s: the song runs into the menu's place" % n)
        if all(d[a:a + len(x)] == x for a, x in parts):
            done += 1
            continue
        if check:
            sys.exit("FAIL glyph banks: %s does not hold its bank" % p)
        w = bytearray(orig(p, known))
        for a, x in parts:  # (inside the file: SEL's reserved place, the gap before CENP's sound banks, the tile tables' ends)
            if n != "SEL" and any(w[a:a + len(x)]):
                sys.exit("FAIL glyph banks: %s is not empty at 0x%X" % (p, a))
            w += bytes(max(0, a + len(x) - len(w)))
            w[a:a + len(x)] = x
        open(p, "wb").write(w)
        done += 1
    print("glyph banks: %d stage files hold theirs" % done)


def ends():
    """BIN name -> the end of its overlay (.bss too), from the linked files"""
    out = {}
    for f in glob.glob("build/us/*.elf") + glob.glob("build/us/mod/*/*.elf"):
        e = 0
        for l in subprocess.run(["mipsel-linux-gnu-objdump", "-h", f], capture_output=True, text=True).stdout.splitlines():
            q = l.split()
            if len(q) > 5 and q[0].isdigit():
                a, z = int(q[3], 16), int(q[2], 16)
                if 0x80180000 <= a < 0x801F0000:
                    e = max(e, a + z)
        n = re.sub(r"^(st|bo)", "", os.path.basename(f)[:-4]).upper()
        if e:
            out[n] = max(e, out.get(n, 0))
    return out


BOX = {(y, x) for y in range(2, 13) for x in range(11) if y in (2, 12) or x in (0, 10)}


def bank(cs, cells, box=False):
    """box: the first cell (code 0) is the box a missing glyph is drawn as"""
    cs = sorted(cs)
    return struct.pack("<HH", 0x474B, len(cs) + box) + (b"\0\0" if box else b"") + b"".join(struct.pack("<H", c) for c in cs) + (
        C16.enc16(BOX) if box else b"") + b"".join(cells[(c - LO) * 16:(c - LO) * 16 + 16] for c in cs)


# files loaded in a stage's place under its id
SAME = {"CENP": "CEN", "BO6RIC2": "BO6"}
# the Saturn's stages: their linked files' names
ELF = {"TE1": "GDN", "TE2": "PRS", "TE3": "RGDN", "TE4": "RPRS", "TE5": "SLB"}


def main():
    mp = load_map()
    # a character's code never changes and none is dropped: texts written as bytes would show another character, silently
    pins = KO_WK + "/P4시험/ko_glyph_pins.json"
    old = json.load(open(pins, encoding="utf-8")) if os.path.exists(pins) else {}
    lost = [c for c, v in old.items() if mp.get(c) != v]
    if lost:
        sys.exit("FAIL glyph banks: the map lost or moved: " + "".join(lost))
    json.dump(mp, open(pins, "w", encoding="utf-8"), ensure_ascii=False)
    raw = open(KO_WK + "/P4시험/" + FP.P["blk_name"], "rb").read()
    ext = open(KO_WK + "/P4시험/ko_glyph_ext_v14j.bin", "rb").read()
    assert len(ext) == 64 * 23
    raw = ext + raw
    cells = bytearray()
    for n in range(len(raw) // 23):
        px = C16.dec23(raw[n * 23:n * 23 + 23])
        e = C16.enc16(px)
        if C16.dec16(e) != px:
            sys.exit("ko_glyph_banks: code 0x%04X does not fit the 16-byte cell" % (LO + n))
        cells += e
    play, menu = sets(mp)
    os.makedirs(OUT + "/stage", exist_ok=True)
    play |= common(mp, play, menu)
    # the memory card's messages in a save room (some of their characters are the menu's too: its bank is not there then)
    save = codes(rd("src/dra/gen/us/ko_save_str.h"))
    assert len(save) > 40 and mp["예"] in save, len(save)
    play |= save
    # the stages' message boxes (mist door, sealed door, NO4's bridge): their text is in the resident pack, not in the stages
    f = open(KO_WK + "/P4시험/ko_field.bin", "rb").read()
    field = {x[0] << 8 | x[1] for i in range(0, len(f), 56) for x in re.findall(rb"[\xF0-\xF3][\x00-\xFF]", f[i + 2:i + 56].split(b"\0")[0])}
    assert len(field) > 20 and field <= set(mp.values()), len(field)
    play |= field
    unread()
    lines = script(mp)
    whole = play
    play = title(mp, play)
    com = whole - play
    assert 100 < len(com) < 260, len(com)
    combin = bank(com, cells)
    open(OUT + "/common.bin", "wb").write(combin)
    sound = b"\0".join(bytes.fromhex(h) for a, h in json.load(open("src/dra/gen/us/ko_sound_arc.json"))["patches"])
    ids = {}
    gh = rd("include/game.h")
    for n, v in re.findall(r"STAGE_(\w+) = (0x[0-9A-Fa-f]+),", gh):
        ids[n] = int(v, 16)
    for n, b in re.findall(r"STAGE_(\w+) = STAGE_(\w+) \| STAGE_INVERTEDCASTLE_FLAG", gh):
        ids[n] = ids[b] | 0x20
    # the Saturn's areas are played under other ids than their files' slots (include/mod/stages.h; TE5, the boss stage, keeps its own)
    sh = rd("mods/sotn-ultimate/include/mod/stages.h")
    for n, m in (("TE1", "GDN"), ("TE2", "PRS"), ("TE3", "RGDN"), ("TE4", "RPRS")):
        ids[n] = int(re.search(r"#define MOD_STAGE_%s (0x[0-9A-Fa-f]+)" % m, sh)[1], 16)
    end = ends()
    place, need, bad = {}, {}, []
    known = json.load(open(OUT + "/orig.json")) if os.path.exists(OUT + "/orig.json") else {}
    songs = song_stages()
    lyrics = codes(rd("mods/sotn-ultimate/src/easy/song_str.h"))
    assert len(lyrics) > 50, len(lyrics)
    raw = {}
    for p in sorted(glob.glob("build/us/*.BIN")):
        n = os.path.basename(p)[:-4]
        i = ids.get(SAME.get(n, n))
        if i is not None and i < 0x4B and n not in ("MAD", "SEL"):
            raw[n] = bin_codes(orig(p, known))
    noise = set.intersection(*raw.values())  # (the same tables in every overlay, read as Hangul)
    assert len(raw) > 50 and len(noise) < 48, (len(raw), len(noise))
    for p in sorted(glob.glob("build/us/*.BIN")):
        n = os.path.basename(p)[:-4]
        i = ids.get(SAME.get(n, n))
        if i is None or i >= 0x4B or n == "MAD":  # (MAD: the debug room, never loaded in a game; its file keeps the retail size)
            continue
        d = orig(p, known)
        if n == "SEL":  # its bank has a place inside it (src/st/sel/cutscene.c)
            a, room = sel_bank()
            cs = (bin_codes(d[:a] + bytes(room) + d[a + room:]) - noise) | bin_codes(sound) | src_codes("src/st/sel/*.[ch]", "mods/sotn-ultimate/src/main_menu/*.[ch]")
            for b, q in lines:
                if b in d:
                    cs |= q
            cs = (cs & set(mp.values())) - play
            need[n], place[i] = cs, 0x80180000 + a
            selroom = room
            continue
        cs = (raw[n] - noise) | src_codes("src/st/%s/*.[ch]" % n.lower(), "src/st/%s/gen/*.h" % n.lower())
        for b, q in lines:
            if b in d:
                cs |= q
        cs = (cs & set(mp.values())) - play
        if n in songs:
            cs |= lyrics - play
        if n == "LIB":  # (the shop shows the items' descriptions, which are otherwise the pause menu's; the voice cast's names)
            cs |= menu - play
            cs |= src_codes("mods/sotn-ultimate/src/audio/lib_sound_test_cast.h") - play
        cs -= com
        need[n] = cs
        e = end.get(ELF.get(n, n)) or end.get(SAME.get(n, n))
        if e is None:
            bad.append("%s: no linked file to read its end from" % n)
            continue
        size = len(d)
        if size > 0x60000:  # (CENP.BIN: her sound banks follow the overlay at 0x60000)
            size = 0
        place[i] = max(place.get(i, 0), (max(e, 0x80180000 + size) + 4 + 7) & ~7)  # (the common bank's place: the 4 bytes before)
    menu -= whole
    open(OUT + "/play.bin", "wb").write(bank(play, cells, True))
    open(OUT + "/menu.bin", "wb").write(bank(menu, cells))
    inv = {v: k for k, v in mp.items()}
    print("glyph banks: found in every stage's data, no text: %s" % "".join(inv.get(c, "?") for c in sorted(noise)))
    tbl = [0] * 0x4B
    info = {"play": len(play), "common": len(com), "menu": len(menu), "stage": {}}
    for n, cs in need.items():
        i = ids[SAME.get(n, n)]
        if i not in place:  # (an empty bank too: the menu follows it)
            continue
        b = bank(cs, cells)
        a = place[i]
        info["stage"][n] = {"id": i, "at": hex(a), "codes": len(cs), "bytes": len(b), "room": TOP - a}
        if n in songs or n in TAILS:
            info["stage"][n]["song"] = hex((a + len(b) + 3) & ~3)
            info["stage"][n]["obj"] = TAILS.get(n, "song")
        if n == "SEL":
            assert a % 8 == 0, hex(a)
            if len(b) > selroom:
                bad.append("SEL: its bank is %d B, KO_SEL_BANK %d" % (len(b), selroom))
        elif a + len(b) > TOP:
            bad.append("%s: bank %d B at 0x%08X, %d over 0x801E0000" % (n, len(b), a, a + len(b) - TOP))
        if a >= TOP + 0x2000:
            sys.exit("ko_glyph_banks: %s ends at 0x%08X?" % (n, a))
        tbl[i] = (a - 0x80180000) // 8
        open(OUT + "/stage/%s.bin" % n, "wb").write(b)
    open(OUT + "/tbl.bin", "wb").write(struct.pack("<75H", *tbl))
    # Alucard's menu after the bank (and the song): one place for the files that share a stage id, none when it does not fit
    at, mtbl = {}, [0] * 0x4B
    for n, v in info["stage"].items():
        e = int(v["song"], 16) + SONG_ROOM if "song" in v else int(v["at"], 16) + v["bytes"]
        at[v["id"]] = max(at.get(v["id"], 0), (e + 7) & ~7)
    left, bad2 = [], []
    for n, v in info["stage"].items():
        if n == "SEL":
            continue
        a = at[v["id"]]
        t = None
        k = 0
        if a + MP.ROOM <= TOP:
            v["menu"], r = [(a, MP.ROOM)], TOP - a - MP.ROOM
        else:  # (its file is full: the ends of the save rooms' tile tables)
            t = MP.tails(orig("build/us/%s.BIN" % n, known))
            if sum(z for _, z in t[:2]) < MP.ROOM or sum(w["id"] == v["id"] for w in info["stage"].values()) != 1:
                bad2.append("%s: no room for Alucard's menu: %d B after its bank, ends %s" % (n, TOP - a, t))
                continue
            v["menu"], r = t[:2], sum(z for _, z in t) - MP.ROOM
            if "song" in v:  # (its code: the third end)
                if len(t) < 3 or int(v["song"], 16) + 8 > TOP:
                    bad2.append("%s: no room for its own code" % n)
                    continue
                v["far"], r = hex(t[2][0]), r - t[2][1]
            k = 3 if "song" in v else 2
            known[n] = known[n][:2] + [(x - 0x80180000, z) for x, z in t[:k]]
        c = (a + MP.ROOM + 7) & ~7
        if k == 0 and c + len(combin) <= TOP:
            r = TOP - c - len(combin)
        else:  # (the next end)
            t = t or MP.tails(orig("build/us/%s.BIN" % n, known))
            if len(t) <= k or t[k][1] < len(combin) or sum(w["id"] == v["id"] for w in info["stage"].values()) != 1:
                bad2.append("%s: no room for the common characters: %d B, ends %s" % (n, len(combin), t))
                continue
            c = t[k][0]
            assert c % 8 == 0, hex(c)
            known[n] = known[n][:2] + [(x - 0x80180000, z) for x, z in t[:k + 1]]
        v["common"] = hex(c)
        mtbl[v["id"]] = (v["menu"][0][0] - 0x80180000) // 8
        left.append((r, n, len(v["menu"])))
    left.sort()
    open(OUT + "/room.txt", "w").write("".join("%7d %s%s\n" % (r, n, "  (in its tile tables)" if k > 1 else "") for r, n, k in left))
    print("glyph banks: Alucard's menu in %d stage files; least room left after it: %s" % (len(left), ", ".join("%s %d" % (n, r) for r, n, _ in left[:4])))
    if any(r < 1024 for r, _, _ in left):
        print("NOTE glyph banks: under 1 KB left: " + ", ".join(n for r, n, _ in left if r < 1024))
    if bad2:
        sys.exit("\n".join("FAIL glyph banks: " + x for x in bad2))
    open(OUT + "/menutbl.bin", "wb").write(struct.pack("<75H", *mtbl))
    json.dump(info, open(OUT + "/banks.json", "w"), indent=1)
    json.dump(known, open(OUT + "/orig.json", "w"), indent=1)
    print("glyph banks: common %d codes %d B" % (len(com), len(combin)))
    print("glyph banks: play %d codes %d B, menu %d codes %d B, %d stage banks (largest %s)" % (
        len(play), os.path.getsize(OUT + "/play.bin"), len(menu), os.path.getsize(OUT + "/menu.bin"), len(info["stage"]),
        max(((v["bytes"], k) for k, v in info["stage"].items()), default=None)))
    if bad:
        print("\n".join("FAIL glyph banks: " + x for x in bad))
        sys.exit(1)


if __name__ == "__main__":
    if sys.argv[1:] in (["--apply"], ["--check"]):
        apply(sys.argv[1] == "--check")
    else:
        main()
