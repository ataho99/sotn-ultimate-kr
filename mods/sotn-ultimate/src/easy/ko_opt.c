// SPDX-License-Identifier: AGPL-3.0-or-later
// SOTN Ultimate (Korean build): the option popups' rows in Hangul, linked into the Korean pack (tools/build_newarea.sh).
// The rows themselves are the resident's table (src/pause_menu/options.c) and, for the cheats and the costume, the two
// pause menus' (sysopt.c, charmenu.c). The 8px Hangul renderer keeps one set of cells a frame, so a window's strings are
// gathered (KoOptAdd, mod/korean.h KO_OPT_ADD) and drawn in one go (KoOptFlush), the locked ones apart, grey.
#include <game.h>
#include "../pause_menu/sysopt_ko_str.h" // the strings (gen_ko_cfg.py)

static const char ko_xset_cheats[] = "\xF2\x02\xF0\x90\xFF\x00"; // the row that opens the cheats (ko_str39: the System list's row before 1.6)

#define OPT_MAX 24
extern s32 D_8013784C; // menu.c: 1 = grey text
extern u32 g_KoEqGrey; // eq_core.c: a bit for each name drawn grey (0: as D_8013784C is)
void KO_EqSelDraw(const char** names, const s32* xs, const s32* ys, s32 count, MenuContext* ctx); // eq_sel.c

// (.data: the pack has no .bss)
static const char* g_OptStr[OPT_MAX] = {ko_xset_on};
static s32 g_OptX[OPT_MAX] = {1};
static s32 g_OptY[OPT_MAX] = {1};
static u32 g_OptGrey = 1; // bit per string (non-zero start; cleared with the count)
static s32 g_OptN = -1;

static const char* const g_CheatKo[MOD_SYS_NCHEAT + MOD_SYS_NACT] = {
    ko_xset_c0, ko_xset_c1, ko_xset_c2, ko_xset_c3, ko_xset_c4, ko_xset_c5, ko_xset_c6, ko_xset_c7, ko_xset_c8,
    ko_xset_c9, ko_xset_a0, ko_xset_a1, ko_xset_a2, ko_xset_a3, ko_xset_a4, ko_xset_a5, ko_xset_a6, ko_xset_a7};

// options.c's words, KO_OPT_TEXT(n). A string is drawn as it is (Korean from the menus, or 1.6's English)
static const char* const g_OptKo[] = {ko_xset_r0, ko_xset_r1, ko_xset_r2, ko_xset_r3,
                                      ko_xset_r4, ko_xset_sat, ko_xset_on, ko_xset_off};

void KoOptAdd(const char* str, s32 x, s32 y) {
    s32 i = (s32)str - 0x100; // KO_OPT_CHEAT(i)

    if (g_OptN < 0) {
        g_OptN = 0;
        g_OptGrey = 0;
    }
    if (g_OptN >= OPT_MAX) {
        return;
    }
    if (i == -1) {
        str = ko_xset_cheats;
    } else if (i >= 0 && i < LEN(g_CheatKo)) {
        str = g_CheatKo[i];
    } else if (i >= 0x20 && i < 0x20 + LEN(g_OptKo)) {
        str = g_OptKo[i - 0x20];
    }
    g_OptStr[g_OptN] = str;
    g_OptX[g_OptN] = x;
    g_OptY[g_OptN] = y;
    if (D_8013784C) {
        g_OptGrey |= 1 << g_OptN;
    }
    g_OptN++;
}

// (one call: a second one, for the grey rows alone, loaded its characters over the first's)
void KoOptFlush(MenuContext* ctx) {
    if (g_OptN > 0) {
        g_KoEqGrey = g_OptGrey;
        KO_EqSelDraw(g_OptStr, g_OptX, g_OptY, g_OptN, ctx);
        g_KoEqGrey = 0;
    }
    D_8013784C = 0;
    g_OptN = -1;
}
