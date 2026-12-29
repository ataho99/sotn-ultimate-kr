// SPDX-License-Identifier: AGPL-3.0-or-later
// SOTN Ultimate (Korean build): the song subtitles (Nocturne, I Am the Wind), 12px, bottom centre. Linked once for each stage where
// a song can play (a chair: the faerie's / the sprite's Nocturne; the library's sound test), right after its glyph bank
// (tools/build_ko_song.sh); newarea_sub.c SongRun calls SongTick every frame of play. The state starts anew with the stage.
#include <game.h>
#include "song_str.h"

#define SUB_PRIO_TEXT 0x1F2
#define SUB_PRIO_SHADOW 0x1F1
extern s32 VSync(s32 mode);
s32 SongTick(void);
__asm__(".section .songhead,\"a\"\n"
        ".word 0x474E4F53\n" // KO_SONG_MAGIC
        ".word SongTick\n"
        ".text\n");

// ---- the song subtitle, 12px (the resident KO glyph block via the game's func_80106A28), fixed bottom centre, petal-like effect.
// One sprite set per line: SG_N shadows then SG_N texts (the same order as the 8px lines). VRAM tpage 0x1C, bands y 424 / 440 / 456 (10 glyphs each), x half-words 800 + 3 * column
// (the same free strip as the 8px version; the two never show together unless a familiar shouts during a song: that shout then overwrites the strip).
// Effect (frames of play): in 30 = glyph by glyph from the left, each rises 3 px and sharpens (alpha); hold = a very slow 1 px sway per glyph; out 36 = glyph by glyph from
// the left, each drifts up and to the right by a few px and fades. Alpha = additive (text) / subtractive (shadow) blend with the colour scaled; full alpha = opaque text + black shadow.
#define SG_MAX 30
#define SG_IN 30
#define SG_OUT 36
#ifndef SG_Y1
#define SG_Y1 192 /* the lower (or the only) row's top; two rows are 16 px apart */
#endif
#ifndef SG_BLEND_ADD
#define SG_BLEND_ADD 0x20
#define SG_BLEND_SUB 0x40
#endif
static s32 g_SgPrim = -1;
static s32 g_SgN = 1;
static s32 g_SgPhase = 0; // 0 none, 1 in, 2 hold, 3 out
static s32 g_SgT = 1;
static s16 g_SgX[SG_MAX] = {1};
static s16 g_SgY[SG_MAX] = {1};
static const s8 g_SgSway[16] = {0, 0, 1, 1, 1, 1, 0, 0, 0, 0, -1, -1, -1, -1, 0, 0};
#define SG_GLYPH_FN (*(u16* (**)(u32, u16))0x8003C800) /* g_api.func_80106A28 */

static s32 SgAdv(u8 c) {
    return (c & 0xFC) == 0xF0 ? 12 : 6;
}

static void SgFree(void) {
    s32 i = g_SgPrim;

    g_SgPrim = -1;
    g_SgPhase = 0;
    if (i < 0 || i >= MAX_PRIM_COUNT) {
        return;
    }
    if (g_PrimBuf[i].type != PRIM_SPRT || g_PrimBuf[i].tpage != 0x1C ||
        (g_PrimBuf[i].priority != SUB_PRIO_TEXT && g_PrimBuf[i].priority != SUB_PRIO_SHADOW)) {
        return;
    }
    FreePrimitives(i);
}

static void SgShow(const char* r0, const char* r1) {
    const u8* row[2];
    const u8* p;
    Primitive* sh;
    Primitive* t;
    u32 buf[24];
    u16* glyph;
    RECT rc;
    s32 r, cnt, w, x, y, k, i, rows, col, band;
    u16 code;

    SgFree();
    row[0] = (const u8*)r0;
    row[1] = (const u8*)r1;
    rows = *row[1] ? 2 : 1;
    cnt = 0;
    for (r = 0; r < rows; r++) {
        for (p = row[r]; *p; p += ((*p & 0xFC) == 0xF0) ? 2 : 1) {
            if (*p != 0x20) {
                cnt++;
            }
        }
    }
    if (cnt == 0 || cnt > SG_MAX) {
        return;
    }
    g_SgPrim = AllocPrimitives(PRIM_SPRT, cnt * 2);
    if (g_SgPrim < 0) {
        g_SgPrim = -1;
        return;
    }
    g_SgN = cnt;
    sh = &g_PrimBuf[g_SgPrim];
    t = sh;
    for (i = 0; i < cnt; i++) {
        t = t->next;
    }
    k = 0;
    for (r = 0; r < rows; r++) {
        w = 0;
        for (p = row[r]; *p; p += ((*p & 0xFC) == 0xF0) ? 2 : 1) {
            w += SgAdv(*p);
        }
        x = (256 - w) / 2;
        if (x > 248 - w) {
            x = 248 - w;
        }
        if (x < 8) {
            x = 8;
        }
        y = SG_Y1 - (rows - 1 - r) * 16;
        for (p = row[r]; *p; p += ((*p & 0xFC) == 0xF0) ? 2 : 1) {
            if (*p == 0x20) {
                x += 6;
                continue;
            }
            code = ((*p & 0xFC) == 0xF0) ? (u16)((p[0] << 8) | p[1]) : ((const u16*)KO_AREA_ENGTAB)[*p - 0x21]; // ASCII: the KO engtab cell
            glyph = code ? SG_GLYPH_FN(code, 1) : NULL;
            if (glyph != NULL) {
                for (i = 0; i < 24; i++) {
                    buf[i] = ((u32*)glyph)[i];
                }
                col = k % 10;
                band = k / 10;
                rc.x = 800 + col * 3;
                rc.y = 424 + band * 16;
                rc.w = 3;
                rc.h = 16;
                LoadImage(&rc, (u_long*)buf);
                DrawSync(0); // the glyph buffer is the game's single shared one
            }
            t->tpage = 0x1C;
            t->clut = PAL_UNK_1A1; // ink = index 8 = white
            t->u0 = 128 + (k % 10) * 12;
            t->v0 = 168 + (k / 10) * 16;
            t->u1 = 12;
            t->v1 = 16;
            t->priority = SUB_PRIO_TEXT;
            t->drawMode = DRAW_HIDE;
            sh->tpage = 0x1C;
            sh->clut = PAL_UNK_1A1;
            sh->u0 = t->u0;
            sh->v0 = t->v0;
            sh->u1 = 12;
            sh->v1 = 16;
            sh->priority = SUB_PRIO_SHADOW;
            sh->drawMode = DRAW_HIDE;
            g_SgX[k] = x;
            g_SgY[k] = y;
            t = t->next;
            sh = sh->next;
            x += SgAdv(*p);
            k++;
        }
    }
    g_SgPhase = 1;
    g_SgT = 0;
}

// every frame of play: alpha / offsets of every glyph by the phase
static void SgTick(void) {
    Primitive* sh;
    Primitive* t;
    s32 i, a, dx, dy, n, lt, st, v;

    if (g_SgPrim < 0 || g_SgPhase == 0) {
        return;
    }
    if (g_PrimBuf[g_SgPrim].type != PRIM_SPRT || g_PrimBuf[g_SgPrim].tpage != 0x1C) { // the buffer was rebuilt
        g_SgPrim = -1;
        g_SgPhase = 0;
        return;
    }
    n = g_SgN;
    sh = &g_PrimBuf[g_SgPrim];
    t = sh;
    for (i = 0; i < n; i++) {
        t = t->next;
    }
    g_SgT++;
    if (g_SgPhase == 1 && g_SgT >= SG_IN + 12) {
        g_SgPhase = 2;
        g_SgT = 0;
    } else if (g_SgPhase == 3 && g_SgT >= SG_OUT + 12) {
        SgFree();
        return;
    }
    for (i = 0; i < n; i++) {
        a = 16;
        dx = 0;
        dy = 0;
        if (g_SgPhase == 1) {
            st = i * SG_IN / n;
            lt = g_SgT - st;
            a = lt <= 0 ? 0 : (lt >= 12 ? 16 : lt * 16 / 12);
            dy = (16 - a) * 3 / 16;
        } else if (g_SgPhase == 2) {
            dy = g_SgSway[(g_SgT / 4 + i * 3) & 15];
        } else {
            st = i * SG_OUT / n;
            lt = g_SgT - st;
            if (lt < 0) {
                lt = 0;
            }
            a = lt >= 12 ? 0 : 16 - lt * 16 / 12;
            dx = lt / 3;
            dy = -(lt / 3);
            if (dx > 5) {
                dx = 5;
            }
            if (dy < -5) {
                dy = -5;
            }
        }
        if (a <= 0) {
            t->drawMode = DRAW_HIDE;
            sh->drawMode = DRAW_HIDE;
        } else if (a >= 16) {
            t->r0 = t->g0 = t->b0 = 0x80;
            t->drawMode = DRAW_ABSPOS;
            sh->r0 = sh->g0 = sh->b0 = 0;
            sh->drawMode = DRAW_ABSPOS | DRAW_COLORS;
        } else {
            v = a * 8; // 0..127: the colour scale
            t->r0 = t->g0 = t->b0 = v;
            t->drawMode = DRAW_ABSPOS | DRAW_COLORS | DRAW_TRANSP | SG_BLEND_ADD;
            sh->r0 = sh->g0 = sh->b0 = v / 2;
            sh->drawMode = DRAW_ABSPOS | DRAW_COLORS | DRAW_TRANSP | SG_BLEND_SUB;
        }
        t->x0 = g_SgX[i] + dx;
        t->y0 = g_SgY[i] + dy;
        sh->x0 = g_SgX[i] + dx + 1;
        sh->y0 = g_SgY[i] + dy + 1;
        t = t->next;
        sh = sh->next;
    }
}

static void SgHide(void) { // a line ends: the glyphs drift away
    if (g_SgPrim >= 0 && g_SgPhase != 3) {
        g_SgPhase = 3;
        g_SgT = 0;
    }
}

// ---- the songs (Nocturne, I Am the Wind): the vocal phrases' frames (gen_ko_sub8.py) against the real-time clock; a phrase without a text shows nothing.
// g_PlayingXaBgmId (0x8013901C) = the XA music's id - 0x300: 0x3F = Nocturne (the PSP dub = both dub bits clear sings the English recording: its own table),
// 0x3C = I Am the Wind. The clock is VSync(-1) (vblanks, real time: unaffected by pauses and by the ring's slow motion).
#define SONG_XA_ID (*(volatile s32*)0x8013901C)
static s32 g_SongXa = -1;
static s32 g_SongTrk = -1;
static s32 g_SongV0 = 1;
static s32 g_SongCur = -1;
static s32 g_SongShown = -1; // -1: the line on screen is not a song's

static void SongStep(void) {
    s32 id, t, i, n;
    const KoSongLine* tb;

    id = SONG_XA_ID;
    if (id != g_SongXa) {
        g_SongXa = id;
        g_SongCur = -1;
        g_SongTrk = id == 0x3F ? (((MOD_STATUS_FLAGS & (MOD_FLAG_PS1_DUB | MOD_FLAG_JP_DUB)) || MOD_JP_DUB_ON()) ? 0 : 1) : (id == 0x3C ? 2 : -1);
        g_SongV0 = VSync(-1);
        if (g_SongShown >= 0) {
            g_SongShown = -1;
            SgFree();
        }
    }
    if (g_SongTrk < 0) {
        return;
    }
    t = VSync(-1) - g_SongV0;
    if (g_SongTrk == 0) {
        tb = g_KoSong0;
        n = KO_SONG_N0;
    } else if (g_SongTrk == 1) {
        tb = g_KoSong1;
        n = KO_SONG_N1;
    } else {
        tb = g_KoSong2;
        n = KO_SONG_N2;
    }
    for (i = 0; i < n; i++) {
        if (t >= tb[i].a && t < tb[i].b) {
            break;
        }
    }
    if (i == g_SongCur) {
        return;
    }
    g_SongCur = i;
    if (i < n && (*tb[i].r0 || *tb[i].r1)) {
        SgShow(tb[i].r0, tb[i].r1);
        g_SongShown = 0;
    } else if (g_SongShown >= 0) {
        g_SongShown = -1;
        SgHide();
    }
}

s32 SongTick(void) {
    SongStep();
    SgTick();
    return g_SgPhase;
}
