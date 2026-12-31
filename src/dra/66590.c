// SPDX-License-Identifier: AGPL-3.0-or-later
//! PSPO=4,p
#include "dra.h"

#if defined(MOD_KO)
// Korean trial: the Hangul glyphs are not in DRA's
// rodata. build_ko_trial.sh packs BIN/ARC_KO.BIN (trial-only disc file) and
// cd.c's chain loads it to dra.h KO_GLYPH_BLOCK_ADDR (A-gap); this wrapper
// and the blob renderer both read the block.
#endif

void DestroyEntity(Entity* entity) {
    s32 i;
    s32 length;
    u32* ptr;

    if (entity->flags & FLAG_HAS_PRIMS) {
        FreePrimitives(entity->primIndex);
    }

    ptr = (u32*)entity;
    length = sizeof(Entity) / sizeof(u32);
    for (i = 0; i < length; i++)
        *ptr++ = NULL;
}

void DestroyEntitiesFromIndex(s16 startIndex) {
    Entity* pItem;

    for (pItem = &g_Entities[startIndex];
         pItem < &g_Entities[TOTAL_ENTITY_COUNT]; pItem++)
        DestroyEntity(pItem);
}

// Saturn port: the hitbox overlay is only drawn when HD's DebugUpdate sets
// g_DebugHitboxViewMode (always 0 on US); dropped for room
#if !defined(MOD_DRA_STRIP)
void DrawEntitiesHitbox(s32 drawMode) {
    s32 polyCount;
    Entity* entity;
    OT_TYPE* ot;
    TILE* tile;
    DR_MODE* drMode;
    u32 otIdx;
    s16 x, y;

    ot = g_CurrentBuffer->ot;
    tile = &g_CurrentBuffer->tiles[g_GpuUsage.tile];
    drMode = &g_CurrentBuffer->drawModes[g_GpuUsage.drawModes];
    otIdx = 0x1F0;
    for (polyCount = 0, entity = g_Entities; polyCount < 0x40; polyCount++,
        entity++) {
        if (entity->hitboxState == 0)
            continue;
        if (g_GpuUsage.tile >= MAX_TILE_COUNT) {
            break;
        }

        x = entity->posX.i.hi + g_cameraOffsetX;
        y = entity->posY.i.hi + g_cameraOffsetY;
        if (entity->facingLeft) {
            x -= entity->hitboxOffX;
        } else {
            x += entity->hitboxOffX;
        }
        y += entity->hitboxOffY;

        tile->r0 = 0xFF;
        tile->g0 = 0xFF;
        tile->b0 = 0xFF;
        if (entity->hitboxState == 2) {
            tile->r0 = 0;
            tile->g0 = 0xFF;
            tile->b0 = 0;
        }
        tile->x0 = x - entity->hitboxWidth;
        tile->y0 = y - entity->hitboxHeight;
        tile->w = entity->hitboxWidth * 2;
        tile->h = entity->hitboxHeight * 2;
        SetSemiTrans(tile, 1);
        AddPrim(&ot[otIdx], tile);
        tile++;
        g_GpuUsage.tile++;
    }

    for (; polyCount < MAX_TILE_COUNT; polyCount++, entity++) {
        if (entity->hitboxState == 0)
            continue;
        if (g_GpuUsage.tile >= MAX_TILE_COUNT) {
            break;
        }

        x = entity->posX.i.hi + g_cameraOffsetX;
        y = entity->posY.i.hi + g_cameraOffsetY;
        if (entity->facingLeft) {
            x -= entity->hitboxOffX;
        } else {
            x += entity->hitboxOffX;
        }
        y += entity->hitboxOffY;

        tile->r0 = 0xFF;
        tile->g0 = 0xFF;
        tile->b0 = 0xFF;
        if (entity->hitboxState == 1) {
            tile->r0 = 0xFF;
            tile->g0 = 0;
            tile->b0 = 0;
        }
        if (entity->hitboxState == 2) {
            tile->r0 = 0;
            tile->g0 = 0;
            tile->b0 = 0xFF;
        }
        if (entity->hitboxState == 3) {
            tile->r0 = 0xFF;
            tile->g0 = 0;
            tile->b0 = 0xFF;
        }
        tile->x0 = x - entity->hitboxWidth;
        tile->y0 = y - entity->hitboxHeight;
        tile->w = entity->hitboxWidth * 2;
        tile->h = entity->hitboxHeight * 2;
        SetSemiTrans(tile, 1);
        AddPrim(&ot[otIdx], tile);
        tile++;
        g_GpuUsage.tile++;
    }

    if (g_GpuUsage.drawModes < MAX_DRAW_MODES) {
        SetDrawMode(drMode, 0, 0, (drawMode - 1) << 5, &g_Vram.D_800ACD80);
        AddPrim(&ot[otIdx], drMode);
        g_GpuUsage.drawModes++;
    }
}
#endif

#ifdef PLATFORM_PSYZ
u16 g_CharBuffer[0x42]; // needs  more space on PC
#else
u16 g_CharBuffer[0x30];
#endif

u16 g_SjisPages[] = {
#if !IS_VER_INTL
    '踪',   '眷', '翔', '彷', '徨', '苺', '獰', '賤', '贄',
#endif

#ifdef PLATFORM_PSYZ
    0x9F54, // use raw Shift-JIS value for the copyright symbol
#else
    '鬱', // copyright symbol
#endif
#if (VERSION >= VER_JP11 && VERSION < VER_US) || VERSION == VER_JP12
    '憑',
#endif
#if VERSION == VER_JP12
    '顰',
#endif
};

u8 g_CustomGlyphs[][30] = {
#if !IS_VER_INTL
    {
        0x00, 0x20, // □□□□□□□□□□■□□□□□
        0x7C, 0x20, // □■■■■■□□□□■□□□□□
        0x45, 0xFE, // □■□□□■□■■■■■■■■□
        0x45, 0x02, // □■□□□■□■□□□□□□■□
        0x45, 0x02, // □■□□□■□■□□□□□□■□
        0x7C, 0x78, // □■■■■■□□□■■■■□□□
        0x10, 0x00, // □□□■□□□□□□□□□□□□
        0x10, 0x00, // □□□■□□□□□□□□□□□□
        0x51, 0xFE, // □■□■□□□■■■■■■■■□
        0x5C, 0x20, // □■□■■■□□□□■□□□□□
        0x50, 0xA4, // □■□■□□□□■□■□□■□□
        0x50, 0xA2, // □■□■□□□□■□■□□□■□
        0x51, 0x22, // □■□■□□□■□□■□□□■□
        0x5C, 0x20, // □■□■■■□□□□■□□□□□
        0xE0, 0x60, // ■■■□□□□□□■■□□□□□
    },
    {
        0x01, 0x00, // □□□□□□□■□□□□□□□□
        0x11, 0x10, // □□□■□□□■□□□■□□□□
        0x2F, 0xE8, // □□■□■■■■■■■□■□□□
        0x42, 0x84, // □■□□□□■□■□□□□■□□
        0x04, 0x40, // □□□□□■□□□■□□□□□□
        0xFF, 0xFE, // ■■■■■■■■■■■■■■■□
        0x08, 0x20, // □□□□■□□□□□■□□□□□
        0x10, 0x10, // □□□■□□□□□□□■□□□□
        0x3F, 0xF8, // □□■■■■■■■■■■■□□□
        0xD0, 0x16, // ■■□■□□□□□□□■□■■□
        0x1F, 0xF0, // □□□■■■■■■■■■□□□□
        0x10, 0x10, // □□□■□□□□□□□■□□□□
        0x1F, 0xF0, // □□□■■■■■■■■■□□□□
        0x10, 0x10, // □□□■□□□□□□□■□□□□
        0x1F, 0xF0, // □□□■■■■■■■■■□□□□
    },
    {
        0x88, 0x00, // ■□□□■□□□□□□□□□□□
        0x4B, 0xBC, // □■□□■□■■■□■■■■□□
        0x10, 0x84, // □□□■□□□□■□□□□■□□
        0xF8, 0x84, // ■■■■■□□□■□□□□■□□
        0x24, 0xA4, // □□■□□■□□■□■□□■□□
        0x22, 0x94, // □□■□□□■□■□□■□■□□
        0xF8, 0x84, // ■■■■■□□□■□□□□■□□
        0x20, 0x84, // □□■□□□□□■□□□□■□□
        0x21, 0x8C, // □□■□□□□■■□□□■■□□
        0x3A, 0x94, // □□■■■□■□■□□■□■□□
        0xE4, 0xA4, // ■■■□□■□□■□■□□■□□
        0x28, 0x84, // □□■□■□□□■□□□□■□□
        0x40, 0x84, // □■□□□□□□■□□□□■□□
        0x40, 0x84, // □■□□□□□□■□□□□■□□
        0x83, 0x9C, // ■□□□□□■■■□□■■■□□
    },
    {
        0x10, 0x40, // □□□■□□□□□■□□□□□□
        0x10, 0x40, // □□□■□□□□□■□□□□□□
        0x20, 0x40, // □□■□□□□□□■□□□□□□
        0x47, 0xFE, // □■□□□■■■■■■■■■■□
        0x90, 0x80, // ■□□■□□□□■□□□□□□□
        0x10, 0x80, // □□□■□□□□■□□□□□□□
        0x20, 0x80, // □□■□□□□□■□□□□□□□
        0x20, 0xFC, // □□■□□□□□■■■■■■□□
        0x60, 0x84, // □■■□□□□□■□□□□■□□
        0xA1, 0x04, // ■□■□□□□■□□□□□■□□
        0x21, 0x04, // □□■□□□□■□□□□□■□□
        0x21, 0x04, // □□■□□□□■□□□□□■□□
        0x22, 0x08, // □□■□□□■□□□□□■□□□
        0x22, 0x08, // □□■□□□■□□□□□■□□□
        0x24, 0x70, // □□■□□■□□□■■■□□□□
    },
    {
        0x10, 0x40, // □□□■□□□□□■□□□□□□
        0x10, 0x80, // □□□■□□□□■□□□□□□□
        0x23, 0xF8, // □□■□□□■■■■■■■□□□
        0x42, 0x08, // □■□□□□■□□□□□■□□□
        0x93, 0xF8, // ■□□■□□■■■■■■■□□□
        0x12, 0x08, // □□□■□□■□□□□□■□□□
        0x23, 0xF8, // □□■□□□■■■■■■■□□□
        0x20, 0x00, // □□■□□□□□□□□□□□□□
        0x67, 0xFC, // □■■□□■■■■■■■■■□□
        0xA0, 0x40, // ■□■□□□□□□■□□□□□□
        0x20, 0x40, // □□■□□□□□□■□□□□□□
        0x23, 0xFC, // □□■□□□■■■■■■■■□□
        0x20, 0x40, // □□■□□□□□□■□□□□□□
        0x20, 0x40, // □□■□□□□□□■□□□□□□
        0x2F, 0xFE, // □□■□■■■■■■■■■■■□
    },
    {
        0x08, 0x40, // □□□□■□□□□■□□□□□□
        0xFF, 0xFE, // ■■■■■■■■■■■■■■■□
        0x08, 0x40, // □□□□■□□□□■□□□□□□
        0x00, 0x00, // □□□□□□□□□□□□□□□□
        0x1F, 0xF0, // □□□■■■■■■■■■□□□□
        0x11, 0x10, // □□□■□□□■□□□■□□□□
        0x10, 0x90, // □□□■□□□□■□□■□□□□
        0x10, 0x10, // □□□■□□□□□□□■□□□□
        0xFF, 0xFE, // ■■■■■■■■■■■■■■■□
        0x22, 0x10, // □□■□□□■□□□□■□□□□
        0x21, 0x10, // □□■□□□□■□□□■□□□□
        0x20, 0x10, // □□■□□□□□□□□■□□□□
        0x7F, 0xFC, // □■■■■■■■■■■■■■□□
        0x40, 0x20, // □■□□□□□□□□■□□□□□
        0x01, 0xC0, // □□□□□□□■■■□□□□□□
    },
    {
        0x08, 0x40, // □□□□■□□□□■□□□□□□
        0x8F, 0xFE, // ■□□□■■■■■■■■■■■□
        0x54, 0x02, // □■□■□■□□□□□□□□■□
        0x25, 0x42, // □□■□□■□■□■□□□□■□
        0x63, 0x14, // □■■□□□■■□□□■□■□□
        0xA5, 0xF2, // ■□■□□■□■■■■■□□■□
        0x10, 0x00, // □□□■□□□□□□□□□□□□
        0x13, 0xFC, // □□□■□□■■■■■■■■□□
        0x32, 0xA4, // □□■■□□■□■□■□□■□□
        0x57, 0xFE, // □■□■□■■■■■■■■■■□
        0x90, 0x00, // ■□□■□□□□□□□□□□□□
        0x17, 0xFE, // □□□■□■■■■■■■■■■□
        0x10, 0x40, // □□□■□□□□□■□□□□□□
        0x10, 0x40, // □□□■□□□□□■□□□□□□
        0x61, 0xC0, // □■■□□□□■■■□□□□□□
    },
    {
        0x00, 0x48, // □□□□□□□□□■□□■□□□
        0x7C, 0x4E, // □■■■■■□□□■□□■■■□
        0x45, 0xF0, // □■□□□■□■■■■■□□□□
        0x44, 0x24, // □■□□□■□□□□■□□■□□
        0x7C, 0x18, // □■■■■■□□□□□■■□□□
        0x44, 0x6A, // □■□□□■□□□■■□■□■□
        0x45, 0x86, // □■□□□■□■■□□□□■■□
        0x7C, 0x50, // □■■■■■□□□■□■□□□□
        0x44, 0x48, // □■□□□■□□□■□□■□□□
        0x44, 0x5E, // □■□□□■□□□■□■■■■□
        0x45, 0xE0, // □■□□□■□■■■■□□□□□
        0x7C, 0x24, // □■■■■■□□□□■□□■□□
        0x00, 0x18, // □□□□□□□□□□□■■□□□
        0x48, 0x6A, // □■□□■□□□□■■□■□■□
        0x85, 0x86, // ■□□□□■□■■□□□□■■□
    },
    {
        0x10, 0x20, // □□□■□□□□□□■□□□□□
        0x7C, 0x20, // □■■■■■□□□□■□□□□□
        0x10, 0xF8, // □□□■□□□□■■■■■□□□
        0xFE, 0x28, // ■■■■■■■□□□■□■□□□
        0x28, 0x6A, // □□■□■□□□□■■□■□■□
        0x7C, 0x5A, // □■■■■■□□□■□■■□■□
        0x10, 0x8E, // □□□■□□□□■□□□■■■□
        0x1F, 0xF0, // □□□■■■■■■■■■□□□□
        0x10, 0x10, // □□□■□□□□□□□■□□□□
        0x1F, 0xF0, // □□□■■■■■■■■■□□□□
        0x10, 0x10, // □□□■□□□□□□□■□□□□
        0x1F, 0xF0, // □□□■■■■■■■■■□□□□
        0x10, 0x10, // □□□■□□□□□□□■□□□□
        0x1F, 0xF0, // □□□■■■■■■■■■□□□□
        0x70, 0x1C, // □■■■□□□□□□□■■■□□
    },
#endif
    {
        0x07, 0xC0, // □□□□□■■■■■□□□□□□
        0x18, 0x30, // □□□■■□□□□□■■□□□□
        0x20, 0x08, // □□■□□□□□□□□□■□□□
        0x47, 0xC4, // □■□□□■■■■■□□□■□□
        0x48, 0x44, // □■□□■□□□□■□□□■□□
        0x90, 0x12, // ■□□■□□□□□□□■□□■□
        0x90, 0x02, // ■□□■□□□□□□□□□□■□
        0x90, 0x02, // ■□□■□□□□□□□□□□■□
        0x90, 0x02, // ■□□■□□□□□□□□□□■□
        0x90, 0x12, // ■□□■□□□□□□□■□□■□
        0x48, 0x44, // □■□□■□□□□■□□□■□□
        0x47, 0xC4, // □■□□□■■■■■□□□■□□
        0x20, 0x08, // □□■□□□□□□□□□■□□□
        0x18, 0x30, // □□□■■□□□□□■■□□□□
        0x07, 0xC0, // □□□□□■■■■■□□□□□□
    },
#if (VERSION >= VER_JP11 && VERSION < VER_US) || VERSION == VER_JP12
    {
        0x00, 0x00, // □□□□□□□□□□□□□□□□
        0x47, 0xFC, // □■□□□■■■■■■■■■□□
        0x24, 0x40, // □□■□□■□□□■□□□□□□
        0x07, 0xF8, // □□□□□■■■■■■■■□□□
        0x04, 0x40, // □□□□□■□□□■□□□□□□
        0x07, 0xF8, // □□□□□■■■■■■■■□□□
        0x14, 0x40, // □□□■□■□□□■□□□□□□
        0x27, 0xFC, // □□■□□■■■■■■■■■□□
        0x40, 0x04, // □■□□□□□□□□□□□■□□
        0x85, 0x54, // ■□□□□■□■□■□■□■□□
        0x09, 0x44, // □□□□■□□■□■□□□■□□
        0x01, 0x18, // □□□□□□□■□□□■■□□□
        0x48, 0x84, // □■□□■□□□■□□□□■□□
        0x48, 0x12, // □■□□■□□□□□□■□□■□
        0x87, 0xF2, // ■□□□□■■■■■■■□□■□
    },
#endif
#if VERSION == VER_JP12
    {
        0x00, 0x00, // □□□□□□□□□□□□□□□□
        0x40, 0x00, // □■□□□□□□□□□□□□□□
        0x20, 0x00, // □□■□□□□□□□□□□□□□
        0x10, 0x00, // □□□■□□□□□□□□□□□□
        0x08, 0x00, // □□□□■□□□□□□□□□□□
        0x04, 0x00, // □□□□□■□□□□□□□□□□
        0x02, 0x00, // □□□□□□■□□□□□□□□□
        0x01, 0x08, // □□□□□□□■□□□□■□□□
        0x00, 0x88, // □□□□□□□□■□□□■□□□
        0x00, 0x48, // □□□□□□□□□■□□■□□□
        0x00, 0x28, // □□□□□□□□□□■□■□□□
        0x00, 0x18, // □□□□□□□□□□□■■□□□
        0x01, 0xF8, // □□□□□□□■■■■■■□□□
        0x00, 0x00, // □□□□□□□□□□□□□□□□
        0x00, 0x00, // □□□□□□□□□□□□□□□□
    },
#endif
};
// LUT of ceil(index / 2)
u16 D_800AC934[] = {0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8};

#define ExtractBit(x)                                                          \
    x & 1;                                                                     \
    x >>= 1

void* Krom2RawAdd(int sjiscode);
#if defined(MOD_KO)
// v1.6: the glyphs are in banks (dra.h KO_BANK_*): the ones any screen of play may need (always in RAM), the pause menu's
// (its pack, only while the menu is open) and the stage's own (after the stage file, at the place the table gives). A bank:
// magic, count, the codes in order, the 16-byte cells. A code in no bank is drawn as a box: never a blank, never another glyph.
static u8* KoFind(const u16* bank, u16 code) {
    s32 n, lo, hi, m;

    if (bank[0] != KO_BANK_MAGIC) {
        return NULL;
    }
    n = bank[1];
    bank += 2;
    lo = 0;
    hi = n;
    while (lo < hi) {
        m = (lo + hi) >> 1;
        if (bank[m] < code) {
            lo = m + 1;
        } else {
            hi = m;
        }
    }
    if (lo < n && bank[lo] == code) {
        return (u8*)(bank + n) + lo * KO_GLYPH_CELL_BYTES;
    }
    return NULL;
}

static u8* KoCell(u16 code) {
    u8* r = KoFind(KO_BANK_PLAY, code);

    // (the menu's: a reset leaves the menu without its exit steps, and the bank half overwritten)
    if (!r && MOD_KIT->magic == MOD_KIT_MAGIC && g_GameEngineStep == Engine_Menu && g_GameState == Game_Play) {
        r = KoFind(KO_BANK_MENU, code);
    }
    if (!r) {
        u16* b = (u16*)(0x80180000 + (g_StageId < KO_BANK_STAGES ? KO_BANK_TBL[g_StageId] * 8 : 0));

        r = KoFind(b, code);
        // (the characters any stage may need are in every stage's file, not in the resident pack: their place is just before
        // its own bank; KoFind checks the mark there)
        if (!r) {
            r = KoFind((u16*)(0x80180000 + b[-1] * 8), code);
        }
    }
    return r ? r : KoFind(KO_BANK_PLAY, 0); // (its first cell, code 0: the box)
}
#endif

u16* func_80106A28(u16 ch, u16 kind) {
    u8* bitmap;
    u16* srcPtr;
    u16* destPtr;
    u16 i, j, k;
    u16 val0, val1, val2;
    u16 b0, b1, b2, b3;
    u16 dest, dest2;
    u8 row;

    // Krom2RawAdd returns a pointer to 30 bytes: 15 rows of 2 bytes for a
    // bitmap of size 16x15.
#if defined(MOD_KO)
    // Korean trial: KO_GLYPH_BASE + n serves its 30 bytes from ko_glyphs and
    // shares the expansion below (the function returns the expanded scratch
    // buffer, not the raw bitmap, so an early return of raw bytes would skip
    // it). n is computed once and reused for the address.
    u16 n = ch - KO_GLYPH_BASE;
    u16 ko12 = 0;
    if (n < KO_GLYPH_COUNT) {
        bitmap = KoCell(ch);
#ifdef KO_GLYPH_12COL
        ko12 = 1;
#endif
    } else {
        bitmap = (u8*)Krom2RawAdd(ch);
#else
    bitmap = (u8*)Krom2RawAdd(ch);
#endif
    if (bitmap == (u8*)-1) {
        // If the BIOS doesn't contain the character, look up a custom glyph
        srcPtr = g_SjisPages;
        for (i = 0; i < LEN(g_CustomGlyphs); i++) {
            if (ch == *srcPtr++) {
                bitmap = g_CustomGlyphs[i];
            }
        }
        if (bitmap == (u8*)-1) {
            ch = 0x819A; // Use ★ when a character is not found
            bitmap = (u8*)Krom2RawAdd(ch);
        }
    }
#if defined(MOD_KO)
    }
#endif

    srcPtr = g_CharBuffer;
#if defined(MOD_KO)
#ifdef KO_GLYPH_12COL
    if (ko12) {
        // v1.6: cell = 16 B (it was 23: 12 cols x 15 rows; the ink is within 11 x 11 of them). Bits MSB-first: 11 rows of
        // 11 columns from row 2 + n on, n = the two bits at 121 (0; 1 or 2 for the six cells with a tail: , p y g j q),
        // then the next row's first 5 columns (tools/ko_glyph_cell16.py packs and checks them).
        // Ink = stage-1 value 4 (full), same word layout as below:
        // val0 = px0..3, val1 = px4..7, val2 = px8..11, low nibble = left px.
        s32 r = -2 - ((bitmap[15] >> 5) & 3);
        for (i = 0; i < 15; i++, r++) {
            u16 w[3];
            s32 bit = r * 11;
            s32 end = 11;
            w[0] = w[1] = w[2] = 0;
            if (r == 11) {
                bit = 123;
                end = 5;
            }
            if ((u32)r < 12) {
                for (j = 0; j < end; j++, bit++) {
                    if ((bitmap[bit >> 3] >> (7 - (bit & 7))) & 1) {
                        w[j >> 2] |= 4 << ((j & 3) * 4);
                    }
                }
            }
            *srcPtr++ = w[0];
            *srcPtr++ = w[1];
            *srcPtr++ = w[2];
        }
    } else
#endif /* KO_GLYPH_12COL */
#endif /* MOD_KO */
    for (i = 0; i < 15; i++) {
        val0 = val2 = val1 = 0;

        row = *bitmap;

        b0 = ExtractBit(row);
        b1 = ExtractBit(row);
        b2 = ExtractBit(row);
        b3 = ExtractBit(row);

        val1 |= (b0 * 3 + b1) << 0x4;
        val1 |= (b1 * 2 + b2 * 2);
        val0 |= (b2 + b3 * 3) << 0xC;

        b0 = ExtractBit(row);
        b1 = ExtractBit(row);
        b2 = ExtractBit(row);
        b3 = ExtractBit(row);

        val0 |= (b0 * 3 + b1) << 0x8;
        val0 |= (b1 * 2 + b2 * 2) << 0x4;
        val0 |= b2 + b3 * 3;

        bitmap++;

        row = *bitmap;

        b0 = ExtractBit(row);
        b1 = ExtractBit(row);
        b2 = ExtractBit(row);
        b3 = ExtractBit(row);

        val2 |= (b0 * 3 + b1) << 0xC;
        val2 |= (b1 * 2 + b2 * 2) << 0x8;
        val2 |= (b2 + b3 * 3) << 0x4;

        b0 = ExtractBit(row);
        b1 = ExtractBit(row);
        b2 = ExtractBit(row);
        b3 = ExtractBit(row);

        val2 |= b0 * 3 + b1;
        val1 |= (b1 * 2 + b2 * 2) << 0xC;
        val1 |= (b2 + b3 * 3) << 0x8;
        dest = val1; // fake

        *srcPtr++ = val0;
        *srcPtr++ = val1;
        *srcPtr++ = val2;
        bitmap++;
    }

#if defined(MOD_KO)
    // v13n "ⓐ": KO cells are already 12x15 final dots; the kind 1
    // vertical interpolation (15 -> 14 rows, mixes neighbour rows) would squash
    // and blur them, so use the 1:1 row path (kind 0) for KO cells only.
    if (ko12 && kind == 1) {
        kind = 0;
    }
#endif
    destPtr = g_CharBuffer;
    srcPtr = g_CharBuffer;
    switch (kind) {
    case 0:
    case 3:
        for (i = 0; i < 45; i++) {
            val0 = *srcPtr++;
            dest = D_800AC934[(val0 >> 0xC & 0xF) * 4] << 0xC;
            dest |= D_800AC934[(val0 >> 0x8 & 0xF) * 4] << 0x8;
            dest |= D_800AC934[(val0 >> 0x4 & 0xF) * 4] << 0x4;
            dest |= D_800AC934[(val0 >> 0x0 & 0xF) * 4] << 0x0;
            *destPtr++ = dest;
        }
        for (i = 0; i < 3; i++) {
            *destPtr++ = 0;
        }
        break;
    case 1:
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                for (k = 7; k > 0; k--) {
                    val0 = *srcPtr;
                    srcPtr += 3;
                    val2 = *srcPtr;
                    dest = D_800AC934[((val0 >> 0xC & 0xF) * k +
                                       (val2 >> 0xC & 0xF) * (8 - k)) /
                                      2]
                           << 0xC;
                    dest |= D_800AC934[((val0 >> 0x8 & 0xF) * k +
                                        (val2 >> 0x8 & 0xF) * (8 - k)) /
                                       2]
                            << 0x8;
                    dest |= D_800AC934[((val0 >> 0x4 & 0xF) * k +
                                        (val2 >> 0x4 & 0xF) * (8 - k)) /
                                       2]
                            << 0x4;
                    dest |= D_800AC934[((val0 >> 0x0 & 0xF) * k +
                                        (val2 >> 0x0 & 0xF) * (8 - k)) /
                                       2]
                            << 0x0;
                    *destPtr = dest;
                    destPtr += 3;
                }
                srcPtr -= 20;
                destPtr -= 20;
            }
            srcPtr += 21;
            destPtr += 18;
        }
        for (i = 0; i < 6; i++) {
            *destPtr++ = 0;
        }
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                for (k = 3; k > 0; k--) {
                    val0 = *srcPtr;
                    srcPtr += 3;
                    val2 = *srcPtr;
                    dest = D_800AC934[(val0 >> 0xC & 0xF) * k +
                                      (val2 >> 0xC & 0xF) * (4 - k)]
                           << 0xC;
                    dest |= D_800AC934[(val0 >> 0x8 & 0xF) * k +
                                       (val2 >> 0x8 & 0xF) * (4 - k)]
                            << 0x8;
                    dest |= D_800AC934[(val0 >> 0x4 & 0xF) * k +
                                       (val2 >> 0x4 & 0xF) * (4 - k)]
                            << 0x4;
                    dest |= D_800AC934[(val0 >> 0x0 & 0xF) * k +
                                       (val2 >> 0x0 & 0xF) * (4 - k)]
                            << 0x0;
                    *destPtr = dest;
                    destPtr += 3;
                }
                srcPtr -= 8;
                destPtr -= 8;
            }
            srcPtr += 9;
            destPtr += 6;
        }
        for (i = 0; i < 12; i++) {
            *destPtr++ = 0;
        }
        break;
    }
    if (kind == 3) {
        for (i = 0; i < 0x42; i++) {
            dest2 = g_CharBuffer[i];
            if (dest2 & 4) {
                if ((g_CharBuffer[i] & 0xF0) == 0) {
                    g_CharBuffer[i] |= 0x10;
                }
            }
            if (dest2 & 0x40) {
                if ((g_CharBuffer[i] & 0xF00) == 0) {
                    g_CharBuffer[i] |= 0x100;
                }
            }
            if (dest2 & 0x400) {
                if ((g_CharBuffer[i] & 0xF000) == 0) {
                    g_CharBuffer[i] |= 0x1000;
                }
            }
            if ((dest2 & 0x4000) && (i < 0x41)) {
                if ((g_CharBuffer[i + 1] & 0xF) == 0) {
                    g_CharBuffer[i + 1] |= 1;
                }
            }
        }
    }
    return g_CharBuffer;
}

bool LoadMonsterLibrarianPreview(s32 monsterId) {
    if (g_IsUsingCd)
        return false;

    if (g_UseDisk) {
        g_CdStep = CdStep_LoadInit;
        g_LoadFile = CdFile_Monster;
        g_LoadOvlIdx = monsterId;
    } else if (LoadFileSim(monsterId, SimFileType_Monster) < 0) {
        return false;
    }
    return true;
}

void func_801071CC(Primitive* prim, u8 colorIntensity, s32 vertexIndex) {
    switch (vertexIndex) {
    case 0:
        prim->b0 = colorIntensity;
        prim->g0 = colorIntensity;
        prim->r0 = colorIntensity;
        break;
    case 1:
        prim->b1 = colorIntensity;
        prim->g1 = colorIntensity;
        prim->r1 = colorIntensity;
        break;
    case 2:
        prim->b2 = colorIntensity;
        prim->g2 = colorIntensity;
        prim->r2 = colorIntensity;
        break;
    case 3:
        prim->b3 = colorIntensity;
        prim->g3 = colorIntensity;
        prim->r3 = colorIntensity;
        break;
    }
}

void func_80107250(Primitive* prim, u8 colorIntensity) {
    func_801071CC(prim, colorIntensity, 0);
    func_801071CC(prim, colorIntensity, 1);
    func_801071CC(prim, colorIntensity, 2);
    func_801071CC(prim, colorIntensity, 3);
}

void func_801072BC(Primitive* prim) { func_80107250(prim, 0); }

void func_801072DC(Primitive* prim) { func_80107250(prim, 0x80); }

#if !defined(MOD_DRA_STRIP) // no caller anywhere
void func_801072FC(POLY_G4* poly) {
    setRGB0(poly, 0, 0, 0);
    setRGB1(poly, 0, 0, 0);
    setRGB2(poly, 0, 0, 0);
    setRGB3(poly, 0, 0, 0);
}
#endif

#include "../set_prim_rect.h"
