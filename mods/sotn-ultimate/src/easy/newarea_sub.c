// SPDX-License-Identifier: AGPL-3.0-or-later
// SOTN Ultimate (Korean build): the familiars' voice subtitles in 8px, right under the familiar's body and following it (new resident area,
// build_newarea.sh; the replacement of the 12px bottom-of-screen subtitle of tt_002 / tt_003, 094_17). Hooks: the servant overlays' ProcessSfxState
// (src/servant/play_sfx.h) call SubCmd (header entry +20) when the XA voice starts / ends; R1Tick (every frame of play) calls SubFollow.
//  * Text: the 8px plate (KO_8P, resident at 0x801F2000: u16 count, count x u16 glyph code, count x 8 B 1bpp cell) + the aux cells of sub_str.h
//    (gen_ko_sub8.py) for the characters the plate lacks. Every glyph is expanded to a 4 bit 8x8 tile (ink = index 8 of the dialogue window's clut
//    0x1A1, like the 12px subtitle), uploaded with LoadImage into a blank band of the common graphics sheet, VRAM x 800..831 y 424..479 (tpage 0x1C, 16 cells a row; it was x 18.. y 480..511, which
//    Olrox's fire pillar and other off-screen boss effects clear: every one of them is left of x 576; clear of the
//    dialogue buffers y 384..447, the name cells y 448..463, the pickup popup y 464 and Maria's x 0..17) and drawn as an 8x8 SPRT.
//  * Primitive marker (type SPRT + priority + tpage 0x1C): after a room / stage load the buffer is rebuilt; an index is freed only while the head still
//    carries it. Failure = no subtitle, never a wait.
//  * SUB_SHADOW: a second set of sprites, black (DRAW_COLORS, colour 0) one pixel right and down, behind the text.
//  * The short SPU shouts of the sword / Nose Devil / Sprite familiars (ids 0x885-0x8B8) have no end event: they go through the game's PlaySfx slot in
//    g_api (RAM 0x8003C7DC), which SubFollow points at SpuSfxHook (the original address is read from the slot and called through), and a line with a
//    frame count (g_KoSub8Lines.frames) is shown for that long.
//  * The state is .data (non-zero start values): the area has no .bss.
#include <game.h>
#include "sub_str.h"
#include "ko_voice.h"

#ifndef SUB_SHADOW
#define SUB_SHADOW 1 // 1 = black shadow behind the white text, 0 = plain
#endif
#ifndef SUB_DY
#define SUB_DY 18 // from the familiar's position (posY) down to the top of the first row: under the body (measured on the faerie / the demon)
#endif
#ifndef SUB_FAM_R /* the familiar line colour (multiplies the white ink; 0x80 = 1.0): default gold (255,215,0) */
#define SUB_FAM_R 0x78 /* (240,200,90) calm gold, #3842 */
#define SUB_FAM_G 0x64
#define SUB_FAM_B 0x2D
#endif
// shadow (#3845, the user chose "only the lower-right shadow"): every line, all six colours, one black set 1 px right and down behind the text
#define SUB_ENTITY 4 // SERVANT_ENTITY_INDEX
#define SUB_PRIO_TEXT 0x1F2 // over the HP bar (0x1F0)
#define SUB_PRIO_SHADOW 0x1F1
#define SUB_COLMAX 23 // cells per row of text; in VRAM the rows follow each other, 16 cells a line (the familiar's two, the player's, the boss's: 92 of 112)
#define SUB_TPAGE 0x1C
#define SUB_VX 800
#define SUB_VY 424
#define SUB_PLATE KO_AREA_8P
#define SPU_SLOT ((volatile u32*)0x8003C7DC) /* g_api.PlaySfx */
extern void PlaySfx(s32 sfxId); // the DRA's own function (the slot's original value; resolved against the built DRA by build_newarea.sh)

// the lines on screen, one of each kind: the familiar's (or a voice's no text box shows), the player's shout, the boss's
typedef struct {
    s32 prim;       // the first sprite (shadows first, then the text); -1: none
    s32 cnt;        // glyph sprites per set
    s32 timer;      // frames left; -1: until LineFree
    s32 ent;        // whose (his index in g_Entities), -1: a fixed spot
    s32 id;         // his id (another there: he is gone, the line stays where he was)
    s32 dy;         // from his position down to the line (< 0: over him)
    s32 x, y;
    u32 rgb;
    const char* r0; // the rows (r1 may be empty)
    const char* r1;
} SubLine;
#define LINE_OFF {-1, 0, -1, -1, 0, 0, 0, 0, 0, ko_song_empty, ko_song_empty}
static SubLine g_Lines[3] = {LINE_OFF, LINE_OFF, LINE_OFF};
#define LINE_FAM (&g_Lines[0])
#define LINE_BOSS (&g_Lines[2])
static u32 g_SpuOrig = 1;   // the PlaySfx the slot held before our hook (non-zero start)
#ifdef SUB_DEBUG
static s32 g_SubDbg = 1;   // SUB_DEBUG
static s32 g_SpuDbg = 1;   // SUB_DEBUG: a test writes an SPU id here: it is played through the game's PlaySfx slot like a familiar overlay does   // SUB_DEBUG: a test writes a voice id here (> 1) and the next SubFollow shows it
#endif

static s32 SubAdv(u8 c) {
    if ((c & 0xFC) == 0xF0) {
        return 8; // Hangul / ellipsis
    }
    return c == '?' ? 6 : 4; // space, , . ! ?
}

// the 8 B cell of a glyph code: the aux cells first, then the plate; NULL when neither has it
static const u8* SubCell(u16 code) {
    const u8* plate = (const u8*)SUB_PLATE;
    s32 i, n;

    for (i = 0; i < KO_SUB8_NAUX; i++) {
        if (g_KoSub8AuxCode[i] == code) {
            return &g_KoSub8AuxCell[i * 8];
        }
    }
    n = *(const u16*)plate;
    for (i = 0; i < n; i++) {
        if (((const u16*)(plate + 2))[i] == code) {
            return plate + 2 + n * 2 + i * 8;
        }
    }
    return KO_VOICE->cell(code);
}

#define SUB_STEP(p) (((*(p) & 0xFC) == 0xF0) ? 2 : 1)

// (v1.6: one set of routines for the familiars' lines and the field voices, which look the same; they were two copies)
static void RowPrimFree(s32 i) {
    if (i < 0 || i >= MAX_PRIM_COUNT) {
        return;
    }
    if (g_PrimBuf[i].type != PRIM_SPRT || g_PrimBuf[i].tpage != SUB_TPAGE ||
        (g_PrimBuf[i].priority != SUB_PRIO_TEXT && g_PrimBuf[i].priority != SUB_PRIO_SHADOW)) {
        return;
    }
    FreePrimitives(i);
}

// a row's glyph sprites (spaces have none)
static s32 RowCount(const char* s) {
    const u8* p;
    s32 n = 0;

    for (p = (const u8*)s; *p; p += SUB_STEP(p)) {
        if (*p != 0x20) {
            n++;
        }
    }
    return n;
}

// one row, centred on px: the shadow sprites from *shp on, the text ones from t on; vy = its first cell in VRAM; mode 0: upload + style, then place; 1: place
// only. Returns the next text sprite (*shp: the next shadow one)
static Primitive* RowDraw(const char* s, Primitive* t, Primitive** shp, s32 px, s32 y, s32 vy, u32 rgb, s32 mode) {
    const u8* p;
    const u8* cell;
    Primitive* sh = *shp;
    Primitive* q;
    RECT rc;
    u32 tile[8]; // one glyph's 4 bit tile (32 B), uploaded with a DrawSync before the next
    s32 w, x, i, n, col;

    w = 0;
    for (p = (const u8*)s; *p; p += SUB_STEP(p)) {
        w += SubAdv(*p);
    }
    x = px - w / 2;
    if (x > 248 - w) { // not past the edges
        x = 248 - w;
    }
    if (x < 8) {
        x = 8;
    }
    col = 0;
    for (p = (const u8*)s; *p; p += SUB_STEP(p)) {
        if (*p != 0x20) {
            if (mode == 0) {
                cell = SubCell(((*p & 0xFC) == 0xF0) ? (u16)((p[0] << 8) | p[1]) : *p);
                if (cell != NULL) {
                    for (i = 0; i < 8; i++) { // 1bpp (MSB first) -> 4 bit, ink = 8, pixel 0 in the low nibble
                        tile[i] = 0;
                        for (n = 0; n < 8; n++) {
                            if (cell[i] & (0x80 >> n)) {
                                tile[i] |= 8 << (n * 4);
                            }
                        }
                    }
                    rc.x = SUB_VX + ((vy + col) & 15) * 2;
                    rc.y = SUB_VY + ((vy + col) >> 4) * 8;
                    rc.w = 2;
                    rc.h = 8;
                    LoadImage(&rc, (u_long*)tile);
                    DrawSync(0); // the tile buffer is reused
                }
                for (q = t, i = SUB_PRIO_TEXT;; q = sh, i = SUB_PRIO_SHADOW) {
                    q->u0 = (SUB_VX - 768) * 4 + ((vy + col) & 15) * 8;
                    q->v0 = SUB_VY - 256 + ((vy + col) >> 4) * 8;
                    q->u1 = q->v1 = 8;
                    q->tpage = SUB_TPAGE;
                    q->clut = PAL_UNK_1A1; // the dialogue window's clut: ink = index 8 = white
                    n = i == SUB_PRIO_TEXT ? rgb : 0; // the shadow is black (DRAW_COLORS)
                    q->r0 = n >> 16;
                    q->g0 = n >> 8;
                    q->b0 = n;
                    q->priority = i;
                    q->drawMode = cell != NULL ? (DRAW_ABSPOS | DRAW_COLORS) : DRAW_HIDE;
                    if (q == sh) {
                        break;
                    }
                }
            }
            t->x0 = x;
            t->y0 = y;
            t = t->next;
            sh->x0 = x + 1; // the shadow: 1 px right and down (#3845)
            sh->y0 = y + 1;
            sh = sh->next;
            col++;
        }
        x += SubAdv(*p);
    }
    *shp = sh;
    return t;
}

// one or two rows (r1 may be empty) at px, py, kept on the screen; prim: the shadows' cnt sprites, then the text's
static void RowsDraw(const char* r0, const char* r1, s32 prim, s32 cnt, s32 px, s32 py, s32 vy, u32 rgb, s32 mode) {
    Primitive* sh = &g_PrimBuf[prim];
    Primitive* t = sh;
    s32 max = *r1 ? 210 : 218; // not under the bottom edge (rows 20..226 are on the screen)

    while (cnt-- > 0) {
        t = t->next;
    }
    if (py > max) {
        py = max;
    }
    if (py < 22) {
        py = 22;
    }
    t = RowDraw(r0, t, &sh, px, py, vy, rgb, mode);
    RowDraw(r1, t, &sh, px, py + 8, vy + SUB_COLMAX, rgb, mode);
}
static void LineFree(SubLine* l) {
    s32 i = l->prim;

    l->prim = -1;
    RowPrimFree(i);
}

static void LineLayout(SubLine* l, s32 mode) {
    Entity* e = &g_Entities[l->ent];
    s32 y, d;

    if (l->ent >= 0 && (l == LINE_FAM || e->entityId == l->id)) {
        l->x = e->posX.i.hi;
        l->y = e->posY.i.hi + l->dy;
        if (l->y < 22) { // (as RowsDraw keeps it: the two are told apart below by where they really are)
            l->y = 22;
        }
    }
    y = l->y;
    if (l == LINE_BOSS && g_Lines[1].prim >= 0) { // side by side with the player's: one over the other
        d = l->x - g_Lines[1].x;
        if (d > -80 && d < 80) {
            d = y - g_Lines[1].y;
            if (d > -9 && d < 9) {
                y = g_Lines[1].y + (g_Lines[1].y < 31 ? 9 : -9);
            }
        }
    }
    // (each kind its own cells of the band: the familiar's two rows, the player's, the boss's one)
    RowsDraw(l->r0, l->r1, l->prim, l->cnt, l->x, y, l == LINE_FAM ? 0 : (1 + (l - g_Lines)) * SUB_COLMAX, l->rgb, mode);
}

// shows two rows (r1 may be empty) under entity ent; frames > 0: for that long, else until LineFree
static void LineShow(SubLine* l, const char* r0, const char* r1, s32 frames, s32 ent, s32 dy, u32 rgb) {
    s32 n, cnt;

    LineFree(l); // (the line on screen is replaced)
    cnt = RowCount(r0);
    n = RowCount(r1);
    if (cnt > SUB_COLMAX || n > SUB_COLMAX) {
        return;
    }
    cnt += n;
    if (cnt == 0) {
        return;
    }
    l->prim = AllocPrimitives(PRIM_SPRT, cnt * 2);
    if (l->prim < 0) {
        l->prim = -1;
        return;
    }
    l->cnt = cnt;
    l->r0 = r0;
    l->r1 = r1;
    l->timer = frames > 0 ? frames : -1;
    l->ent = ent;
    l->id = g_Entities[ent].entityId;
    l->dy = dy;
    l->x = g_StageId == STAGE_LIB ? 88 : 128; // the fixed spot (left of the Librarian's menu)
    l->y = l == LINE_BOSS ? 58 : 48;
    l->rgb = rgb;
    LineLayout(l, 0);
}

// every frame: count it down, follow whom it is under
static void LineTick(SubLine* l) {
    if (l->prim < 0) {
        return;
    }
    if (l->timer > 0 && --l->timer == 0) {
        LineFree(l);
        return;
    }
    if (g_PrimBuf[l->prim].type != PRIM_SPRT || g_PrimBuf[l->prim].tpage != SUB_TPAGE) { // the buffer was rebuilt
        l->prim = -1;
        return;
    }
    LineLayout(l, 1);
}

#define SUB_FAM_RGB ((SUB_FAM_R << 16) | (SUB_FAM_G << 8) | SUB_FAM_B)
// a line of g_KoSub8Lines or g_KoVoLines
static void SubShowLine(const u8* p, s32 ent, s32 frames) {
    const u8* r1 = p + 3;

    while (*r1++) {
    }
    LineShow(LINE_FAM, p + 3, r1, frames, ent, SUB_DY, ent < 0 ? 0x808080 : SUB_FAM_RGB);
}

static void SubShow(s32 id) {
    const u8* p;

    p = KO_VOICE->find(g_KoSub8Lines, g_KoSub8Lines + sizeof(g_KoSub8Lines), id);
    if (p) {
        SubShowLine(p, SUB_ENTITY, p[2] * 4);
    }
}


// ---- the song subtitle (newarea_song.c) is not here: it comes with the stages where a song can play, after their glyph bank
static s32 g_SgPhase = 0; // a song line is up (it owns the strip)
static void SongRun(void) {
    u32 a = g_StageId < 0x4B ? ((u16*)KO_AREA_BANKTBL)[g_StageId] : 0;
    u16* b = (u16*)(0x80180000 + a * 8);
    u32* p;

    g_SgPhase = 0;
    // (walking into a stage reads its file while this runs: its head is there before its code. Only once play goes on)
    if (!a || g_GameStep != Play_Default || b[0] != 0x474B) { // (KO_BANK_MAGIC)
        return;
    }
    p = (u32*)((u8*)b + ((4 + b[1] * 18 + 3) & ~3));
    if (p[0] == KO_SONG_MAGIC) {
        g_SgPhase = ((s32 (*)(void))p[1])();
    }
}

// ---- field voices (player / boss): one row, one sprite set (shadow first, then text) per channel, VRAM cells 46.. (ch 0, player) / 69.. (ch 1, enemy) of the band, in the
// same free strip as the 12px song band (not used while a song line is up). The ids come from the DRA SFX ring buffer: the sound driver
// clears each entry it plays at the end of the frame, so ko_voice.c ModSubScan notes them right before it and FldTick shows them on the next frame. Colour = the sprite colour multiply (DRAW_COLORS) on the white ink: no extra palette / VRAM.
// speaker colours (#3842), index = the table's colour column: sprite colour multiply r,g,b (0x80 = 1.0) on the white ink = value * 128 / 255
//  0 player (255,255,255)  1 familiar (240,200,90; used by SUB_FAM_*, not by this table)  2 Maria / NPC (150,210,255)
//  3 normal mob (180,180,180)  4 boss (255,150,150)  5 Dracula / Shaft (210,160,255)
// colours 0, 2 use channel 0 (the player's side), 3, 4, 5 channel 1 (the enemy's side)
static const u32 g_FldRgb[6] = {0x808080, 0x78642D, 0x4B6980, 0x5A5A5A, 0x804B4B, 0x695080};
// who shouts: the player, or the boss of the stage (his entity id, 0: always the first of the stage's; from his position up to over his head)
static const u8 g_FldBoss[6][3] = {
    {STAGE_ST0, 0x1A, 20}, // the Prologue's Dracula
    {STAGE_BO6, 0, 36},     // Richter
    {STAGE_DRE, 0x19, 42},  // the Succubus
    {STAGE_RBO3, 0x17, 52}, // Medusa
    {STAGE_RBO6, 0x17, 72}, // Dracula
    {STAGE_RBO2, 0x16, 60}, // Death
};
static void FldShow(const u8* l, const char* r0) { // (l: g_KoFldPack's line, r0: its text)
    s32 col = l[1] >> 4;
    s32 ch = col == 0 || col == 2 ? 1 : 2; // the player's side / the enemy's side
    s32 who = 0;                           // the player: g_Entities[0]
    s32 dy = 36;
    const u8* b;

    if (g_SgPhase != 0) { // a song line owns the strip
        LineFree(&g_Lines[ch]);
        return;
    }
    if (ch == 2) {
        who = -1;
        for (b = g_FldBoss[0]; b < g_FldBoss[0] + sizeof(g_FldBoss); b += 3) {
            if (b[0] == g_StageId) {
                dy = b[2];
                for (who = STAGE_ENTITY_START; b[1] && g_Entities[who].entityId != b[1];) {
                    if (++who == TOTAL_ENTITY_COUNT) {
                        who = -1;
                        break;
                    }
                }
            }
        }
    }
    LineShow(&g_Lines[ch], r0, ko_song_empty, l[2], who, -dy, g_FldRgb[col]);
}

// find the line of this sound id (stage 0xFF lines: any stage) and show it
static void FldSound(s32 id) {
    const u8* l = g_KoFldPack;
    const u8* p;
    s32 n, v, hit;

    while (l < g_KoFldPack + sizeof(g_KoFldPack)) {
        v = l[4] | (l[5] << 8);
        p = l + 6;
        hit = v == id;
        for (n = l[1] & 15; n > 1; n--) {
            v += *p++;
            if (v == id) {
                hit = 1;
            }
        }
        if (hit && (l[0] == 0xFF || l[0] == (u8)g_StageId)) {
            FldShow(l, (const char*)p);
            return;
        }
        while (*p++) {
        }
        l = p;
    }
}

static void FldTick(void) {
    KoFldQ* q = KO_VOICE->fld;
    s32 i;

    if (g_Timer - q->time <= 1) { // (the last frame's: none from before a load or another game)
        for (i = 0; i < q->n; i++) {
            FldSound(q->id[i] + 0x600);
        }
    }
    q->n = 0;
}

// header entry +20: cmd 1 = show the voice id, 2 = hide
void SubCmd(s32 cmd, s32 id) {
    if (cmd == 1) {
        SubShow(id);
    } else {
        LineFree(LINE_FAM);
    }
}

// the game's PlaySfx for the familiars' shouts: show the line of the id (if it has one), then play the sound as usual
s32 SpuSfxHook(s32 id) {
    if (id >= 0x885 && id <= 0x8B8) {
        SubShow(id);
    }
    // 4012: a stage change loads this area anew (g_SpuOrig back at 1) while the game's table keeps this hook; the first sound before SubFollow's next
    // frame called address 1 and the game froze (the true ending's Richter / Maria scene). The original is the DRA's PlaySfx.
    if (g_SpuOrig < 0x80000000) {
        g_SpuOrig = (u32)PlaySfx;
    }
    return ((s32(*)(s32))g_SpuOrig)(id);
}

// every frame of play (R1Tick): keep the PlaySfx slot on our hook, count a timed line down, follow the familiar
void SubFollow(void) {
    const u8* v;
    SongRun();
    FldTick();
    v = KO_VOICE->tick();
    if (v == KO_VO_STOP) {
        LineFree(LINE_FAM);
    } else if (v) {
        SubShowLine(v, v[1] & 0x40 && g_Entities[SUB_ENTITY].pfnUpdate ? SUB_ENTITY : -1, 0);
    }
    // (the table is rebuilt at stage loads; v1.6: its own hook, inv_music.c ModPlaySfx, first, the same frame, then this one over it)
    if (*SPU_SLOT != (u32)SpuSfxHook && *SPU_SLOT != (u32)PlaySfx) {
        g_SpuOrig = *SPU_SLOT;
        *SPU_SLOT = (u32)SpuSfxHook;
    } else if (g_SpuOrig < 0x80000000) {
        // 3972: death -> title -> load again loads this area anew (g_SpuOrig back at its start value 1) but the game's table (g_api) keeps our hook:
        // the hook called address 1 at the first sound of the next stage and the game froze. The original is the DRA's PlaySfx.
        g_SpuOrig = (u32)PlaySfx;
    }
#ifdef SUB_DEBUG
    if (g_SubDbg > 1) {
        SubShow(g_SubDbg);
        g_SubDbg = 1;
    }
    if (g_SpuDbg > 1) {
        s32 id = g_SpuDbg;

        g_SpuDbg = 1;
        ((s32(*)(s32))*SPU_SLOT)(id);
    }
#endif
    LineTick(LINE_FAM);
    LineTick(&g_Lines[1]);
    LineTick(LINE_BOSS);
}
