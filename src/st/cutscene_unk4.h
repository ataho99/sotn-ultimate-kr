// SPDX-License-Identifier: AGPL-3.0-or-later
#include "ko_font_params.h"
#ifndef CUTSCENE_UNK4_TPAGE
#define CUTSCENE_UNK4_TPAGE 0x10
#endif

#ifndef CUTSCENE_UNK4_V_OFFSET
#define CUTSCENE_UNK4_V_OFFSET 128
#endif

#if defined(KO_DLG16)
/* KO_DLG16: the overlay has the Korean renderer (ko_font_params.h); plain MOD_KO keeps 12 */
#define CUTSCENE_UNK4_V 16
#else
#define CUTSCENE_UNK4_V 12
#endif

void CutsceneUnk4(void) {
    Primitive* prim;

    CutsceneUnk3(g_Dialogue.nextCharY);
    prim = g_Dialogue.prim[g_Dialogue.nextCharY];
    prim->tpage = CUTSCENE_UNK4_TPAGE;
    prim->clut = g_Dialogue.clutIndex;
#if CUTSCENE_EARLY_VER
    prim->x0 = g_Dialogue.startX;
    prim->y0 = g_Dialogue.nextLineY;
    prim->u0 = 0;
    prim->v0 = g_Dialogue.nextCharY * 16 + CUTSCENE_UNK4_V_OFFSET;
    prim->u1 = 0xC0;
    prim->v1 = 16;
#else
    prim->y0 = g_Dialogue.nextLineY;
    prim->u0 = 0;
    prim->x0 = g_Dialogue.startX + 4 - KO_TEXT_DX;
    prim->v0 = g_Dialogue.nextCharY * CUTSCENE_UNK4_V + CUTSCENE_UNK4_V_OFFSET;
    prim->u1 = 0xC0 + KO_TEXT_EXTRA_W;
    prim->v1 = CUTSCENE_UNK4_V;
#endif
    prim->priority = 0x1FF;
    prim->drawMode = DRAW_DEFAULT;
}
