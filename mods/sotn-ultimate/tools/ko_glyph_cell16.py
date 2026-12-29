#!/usr/bin/env python3
"""ko_glyph_cell16.py IN OUT: the 12px glyph block's 23-byte cells (12 x 15, 1bpp) -> the 16-byte cells src/dra/66590.c reads:
11 rows of 11 columns from row 2 + n on, n in two bits, then the next row's first 5 columns. Lossless: every cell is unpacked
again and compared; a glyph with ink outside that window stops the build."""
import sys

def dec23(g): return {(i//12,i%12) for i in range(180) if g[i>>3]>>(7-(i&7))&1}
def enc16(px):
    s=4 if px and max(y for y,x in px)>12 else 2
    if s==4 and min(y for y,x in px)<4: s=3
    base={2:2,3:3,4:4}[s]; bits=[]
    for y in range(base,base+11):
        for x in range(11): bits.append((y,x) in px)
    bits+= [bool((base-2)&2),bool((base-2)&1)] + [ (base+11,x) in px for x in range(5)]
    assert len(bits)==128; r=bytearray(16)
    for i,v in enumerate(bits):
        if v: r[i>>3]|=0x80>>(i&7)
    return bytes(r)
def dec16(r):
    t=[r[i>>3]>>(7-(i&7))&1 for i in range(128)]; base=2+t[121]*2+t[122]; px={(base+i//11,i%11) for i in range(121) if t[i]}|{(base+11,x) for x in range(5) if t[123+x]}; return px

def main():
    b = open(sys.argv[1], "rb").read()
    assert len(b) % 23 == 0, len(b)
    out = bytearray()
    for n in range(len(b) // 23):
        px = dec23(b[n * 23:n * 23 + 23])
        e = enc16(px)
        if dec16(e) != px:
            sys.exit("ko_glyph_cell16: cell %d (code 0x%04X) has ink outside the 16-byte window" % (n, 0xF040 + n))
        out += e
    open(sys.argv[2], "wb").write(out)
    print("ko_glyph_cell16: %d cells, %d -> %d bytes" % (len(b) // 23, len(b), len(out)))


if __name__ == "__main__":
    main()
