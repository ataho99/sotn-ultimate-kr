// SPDX-License-Identifier: AGPL-3.0-or-later
// Item-pickup popup (src/st/popup.h BottomCornerText) Hangul glyph upload.
// Resident in ARC_KO at KO_POP_GLYPH (dra.h), must stay the first/only function (offset 0 = entry).
// The stage overlays draw every popup glyph as an SPRT; a Hangul name code (F0xx pair) is uploaded here as one
// 12x16 4bpp glyph into VRAM slot n (halfword x = 3n, y = 480; n 257..271 from eq_popt.c: tpage 0x1C) and the
// overlay points its SPRT at it (u = (u8)(12n), v = 224, clut 0x1A1).
// DrawSync(0): func_80106A28 returns ONE shared scratch buffer and LoadTPage only queues the upload (ko_blob.c).
#include "ko_equip.h"

#if defined(MOD_KO)

extern u16* func_80106A28(u32 ch, u16 kind);

void KO_PopGlyph(u16 code, s32 n) {
    u_long* g = (u_long*)func_80106A28(code, 0);
    LoadTPage(g, 0, 0, n * 3, 480, 12, 16);
    DrawSync(0);
}

#endif
