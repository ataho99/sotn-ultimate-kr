// SPDX-License-Identifier: AGPL-3.0-or-later
// ko_lz.c: packs Alucard's menu image (tools/build_ko_area.py) for src/pause_menu/exit.c ModKoMenuCopy.
//   ko_lz IN OUT ROOM   IN -> OUT; unpacks OUT again in place (the packed bytes at the end of ROOM bytes, the image from their
//                       start), as the game does, and fails when the two differ or the writing overtakes the reading
// The stream: a bit (from bytes, high first, taken as needed between the plain bytes): 0 = the next plain byte; 1 = a copy: gamma(high part
// of the distance + 1), a plain byte (its low 8 bits), gamma(length - 1). gamma: a 1 ends it, 0 + a bit = one more bit.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned char d[65536], o[65536], w[65536];
static int n, on, bitat = -1, bitn = 8;
static int gam(int v) { int b = 0; while (v >> (b + 1)) b++; return 2 * b + 1; }
static void bit(int b) { if (bitn == 8) { bitat = on++; o[bitat] = 0; bitn = 0; } o[bitat] |= b << (7 - bitn++); }
static void gamma(int v) { int b = 0; while (v >> (b + 1)) b++; while (b--) { bit(0); bit(v >> b & 1); } bit(1); }
static int rbb = 0x80, rs;
static int rbit(void) { int c; if (rbb == 0x80) { rbb = w[rs++]; c = rbb >> 7; rbb = (rbb << 1 | 1) & 0xFF; } else { c = rbb >> 7; rbb = rbb << 1 & 0xFF; } return c; }
static int rgam(void) { int v = 1; while (!rbit()) v = v << 1 | rbit(); return v; }
int main(int c, char** v) {
    FILE* f; int i, room = atoi(v[3]);
    static int cost[65537], len[65536], off[65536];
    f = fopen(v[1], "rb"); n = fread(d, 1, sizeof d, f); fclose(f);
    for (i = n - 1; i >= 0; i--) {
        int k, p, m = 1;
        cost[i] = 9 + cost[i + 1]; len[i] = 1;
        for (p = 1; p <= i && m < n - i; p++) {
            int l = 0, oc;
            if (d[i + m] != d[i - p + m] || d[i] != d[i - p]) continue; // (no longer than what a nearer place gives)
            while (i + l < n && d[i + l] == d[i - p + l]) l++;
            if (l <= m) continue;
            oc = 1 + gam(((p - 1) >> 8) + 1) + 8;
            for (k = m + 1; k <= l; k++) { int t = oc + gam(k - 1) + cost[i + k]; if (t < cost[i]) { cost[i] = t; len[i] = k; off[i] = p; } }
            m = l;
        }
    }
    for (i = 0; i < n; i += len[i])
        if (len[i] == 1) { bit(0); o[on++] = d[i]; }
        else { bit(1); gamma(((off[i] - 1) >> 8) + 1); o[on++] = (off[i] - 1) & 0xFF; gamma(len[i] - 1); }
    while (on & 3) o[on++] = 0;
    memset(w, 0xAA, sizeof w); rs = room - on; memcpy(w + rs, o, on);
    for (i = 0; i < n;) {
        if (rbit()) { int p = (rgam() - 1) << 8, l; p = (p | w[rs++]) + 1; l = rgam() + 1; while (l--) { w[i] = w[i - p]; i++; } }
        else { int b = w[rs++]; w[i++] = b; }
        if (i > rs && i < n) { fprintf(stderr, "ko_lz: the writing overtakes the reading at %d\n", i); return 1; }
    }
    if (i != n || memcmp(w, d, n)) { fprintf(stderr, "ko_lz: not the same back\n"); return 1; }
    f = fopen(v[2], "wb"); fwrite(o, 1, on, f); fclose(f); printf("%d %d\n", n, on);
    return 0;
}