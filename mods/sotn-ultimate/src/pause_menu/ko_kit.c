// SPDX-License-Identifier: AGPL-3.0-or-later
// SOTN Ultimate (Korean build): the menu kit's header (mod/korean.h ModKoKit) and its entry as the menu opens. The kit =
// this, the sheet titles, the menu's glyph bank, then eq_sel.c / eq_ov.c / eq_core.c (the 8px renderer) and
// src/easy/ko_opt.c (the option rows), linked at one place for the three menus (tools/build_komenu.sh)
#include "ko_equip.h"

__asm__(".section .kithead,\"a\"\n"
        ".word 0x54494B4B\n" // MOD_KIT_MAGIC
        ".word KO_EqSelDraw\n"
        ".word KO_EqOvDraw\n"
        ".word KoKitEnter\n"
        ".word KoOptAdd\n"
        ".word KoOptFlush\n"
        ".text\n");

// as the menu opens, and each time a page puts the titles back (charmenu.c KENTER): the portrait first (the titles are
// drawn in g_Pix[0], where it was read)
void KoKitEnter(void) {
    if (MOD_IN_CHAR_MENU()) {
        MOD_CHARMENU_BLOB->porUp();
    }
    func_800F98AC(KO_SHEET_UPLOAD, 0);
    func_800F98AC(KO_SHEET_UPLOAD2, 0x100);
    func_800F98AC(KO_SHEET_UPLOAD3, 0x101); // (title glyphs, sheet row 1)
    KO_EQ_EPOCH++;
}
