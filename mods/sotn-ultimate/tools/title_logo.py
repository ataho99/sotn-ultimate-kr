#!/usr/bin/env python3
# SPDX-License-Identifier: AGPL-3.0-or-later
"""The title screen's logo art (the 512x136 8-bit picture in F_TITLE0.BIN: Korean logo, the version line, "Presented by").
Edit it as a PNG instead of poking bytes.

  title_logo.py extract OUT.png            F_TITLE0.BIN -> indexed PNG (palette = ko_assets/title46/logo_clut0.bin, for looking only;
                                           the pixel values are the game's CLUT0 indices, keep them when you paint)
  title_logo.py apply IN.png [--write]     PNG (indexed, 512x136) -> F_TITLE0.BIN; dry run unless --write; --write also updates manifest.json's sha256
  title_logo.py suffix LETTER [--write]    the version line's last small letter (v0.9.5c -> d, e ...): redraws it in the line's own style
                                           (3960: the title says v0.9.5c, the next build is d; letters c d e are drawn in GLYPH below)
  title_logo.py rows --clear A-B --move A-B:DY [--write]
                                           no PNG needed: clear rows A..B and / or move rows A..B up by DY (negative) / down (positive); e.g. what 3960 did:
                                           --clear 100-112 --move 114-135:-12
Always: the picture is read back after the write and must match; the bytes outside the picture are never touched.
Layout (measured against the live VRAM, 3960): 8 chunks of 64 px; chunk c, row r is at BASE[c] + r*64 (+8192 from row 128 on)."""
import hashlib, json, os, struct, sys
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
ASSET = os.path.normpath(os.path.join(HERE, '..', 'ko_assets', 'title46'))
BIN = os.environ.get('TITLE_LOGO_BIN') or os.path.join(ASSET, 'F_TITLE0.BIN')  # (the override is for dry runs on a copy)
MAN = os.path.join(ASSET, 'manifest.json')
CLUT = os.path.join(ASSET, 'logo_clut0.bin')  # VRAM (512, 240) x 256 halfwords as it is on the title (3960 dump) - preview only
BASE = [131072, 139264, 163840, 172032, 196608, 204800, 229376, 237568]
W, H = 512, 136


def off(r, c):
    return BASE[c] + r * 64 + (8192 if r >= 128 else 0)


def read_img(buf):
    im = np.zeros((H, W), dtype=np.uint8)
    for r in range(H):
        for c in range(8):
            o = off(r, c)
            im[r, c * 64:(c + 1) * 64] = np.frombuffer(bytes(buf[o:o + 64]), dtype=np.uint8)
    return im


def write_img(buf, im):
    for r in range(H):
        for c in range(8):
            o = off(r, c)
            buf[o:o + 64] = bytes(im[r, c * 64:(c + 1) * 64])


def palette():
    if not os.path.exists(CLUT):
        return [(i, i, i) for i in range(256)]
    cl = struct.unpack('<256H', open(CLUT, 'rb').read())
    return [(((p & 31) << 3), (((p >> 5) & 31) << 3), (((p >> 10) & 31) << 3)) for p in cl]


def save_back(buf, new, write):
    chk = bytearray(buf)
    write_img(chk, new)
    assert (read_img(chk) == new).all(), 'readback differs'
    changed = sum(1 for a, b in zip(buf, chk) if a != b)
    sha = hashlib.sha256(bytes(chk)).hexdigest()
    print('bytes changed:', changed, 'new sha256', sha)
    if not write:
        print('dry run (add --write)')
        return
    open(BIN, 'wb').write(bytes(chk))
    man = json.load(open(MAN, encoding='utf-8'))
    for m in man['files']:
        if m['file'] == 'F_TITLE0.BIN':
            assert m['size'] == len(chk)
            m['sha256'] = sha
    json.dump(man, open(MAN, 'w', encoding='utf-8', newline=''), ensure_ascii=False, indent=1)
    print('written; manifest.json updated')


# the small letter after "v0.9.5": fill masks of 7 columns from X 459, the rows from Y 104 (top row tone 244, then 245 x2, then 246), outline index 13
GLYPH = {
    'c': ['.......', '.XXXXX.', 'XX...XX', 'XX.....', 'XX.....', 'XX.....', 'XX...XX', '.XXXXX.'],
    'd': ['.....XX', '.XXXXXX', 'XX...XX', 'XX...XX', 'XX...XX', 'XX...XX', 'XX...XX', '.XXXXXX'],
    'e': ['.......', '.XXXXX.', 'XX...XX', 'XXXXXXX', 'XX.....', 'XX.....', 'XX...XX', '.XXXXX.'],
    'f': ['...XXX.', '..XX.XX', '..XX...', '.XXXXX.', '..XX...', '..XX...', '..XX...', '..XX...'],
    # g (0.9.5g): the body sits on rows 1..5 like c's top, the tail goes one row below the line (rows 6..8) and its outline needs row 113, which is empty
    'g': ['.......', '.XXXXXX', 'XX...XX', 'XX...XX', 'XX...XX', '.XXXXXX', '.....XX', 'XX...XX', '.XXXXX.'],
}
GX, GY = 459, 104
HF = 12  # rows 103..114 are cleared and redrawn (a letter with a tail, like g, needs the rows below the line; rows 113+ are empty on the title)


def draw_suffix(cur, letter):
    new = cur.copy()
    new[GY - 1:GY - 1 + HF, GX:GX + 9] = 0  # rows 103..114, cols 459..467 (col 458 is the 5's / the old outline and stays)
    fill = np.zeros((HF, 9), dtype=bool)
    for r, row in enumerate(GLYPH[letter]):
        for c, ch in enumerate(row):
            if ch == 'X':
                fill[r + 1, c] = True
    for r in range(HF):
        for c in range(9):
            if fill[r, c]:
                y = GY - 1 + r
                tone = 244 if y <= 105 else (245 if y <= 107 else 246)
                new[GY + r - 1, GX + c] = tone
    for r in range(HF):
        for c in range(9):
            if not fill[r, c] and any(0 <= r + dr < HF and 0 <= c + dc < 9 and fill[r + dr, c + dc]
                                      for dr, dc in ((-1, 0), (1, 0), (0, -1), (0, 1))):  # (the game's letters have no outline corners)
                new[GY + r - 1, GX + c] = 13
    return new


def rng(s):
    a, b = s.split('-')
    return int(a), int(b)


def main(a):
    from PIL import Image
    buf = bytearray(open(BIN, 'rb').read())
    cur = read_img(buf)
    if a[0] == 'extract':
        im = Image.fromarray(cur, 'P')
        im.putpalette([v for rgb in palette() for v in rgb])
        im.save(a[1])
        print('wrote', a[1], W, H)
    elif a[0] == 'apply':
        im = Image.open(a[1])
        assert im.mode == 'P' and im.size == (W, H), 'need an indexed %dx%d png' % (W, H)
        save_back(buf, np.array(im, dtype=np.uint8), '--write' in a)
    elif a[0] == 'suffix':
        save_back(buf, draw_suffix(cur, a[1]), '--write' in a)
    elif a[0] == 'rows':
        new = cur.copy()
        for i, x in enumerate(a):
            if x == '--clear':
                lo, hi = rng(a[i + 1])
                new[lo:hi + 1, :] = 0
            if x == '--move':
                span, dy = a[i + 1].split(':')
                lo, hi = rng(span)
                dy = int(dy)
                blk = cur[lo:hi + 1].copy()
                new[lo:hi + 1, :] = 0
                new[lo + dy:hi + 1 + dy, :] = blk
        save_back(buf, new, '--write' in a)
    else:
        print(__doc__)


if __name__ == '__main__':
    main(sys.argv[1:])
