// SPDX-License-Identifier: AGPL-3.0-or-later
// ko_equipreloc: shared declarations for the 4-TU resident tail.
// One link, fixed entry addresses (linker script): sel/ov/enter + core.
// No .bss/.data/.rodata (state = A-gap absolute, tables computed/on-stack).
#include "dra.h"

#if defined(MOD_KO)

#define KO_EQ_SEL_CELLS 64 // groups 0,1,2 (24+24+16)
#define KO_EQ_OV_CELLS 41 // groups 3,4 (24+17)

// Layout (boot-loaded, base/sectors truth in dra.h for cd.c).
// Layout: u16 count, count x u16 codes (LE), count x 8B cells.
#define KO_8P_MAX 512
// Disc LBA: DUMMY.BIN filler (275 zero sectors) at 0x18; KO_8P.BIN spliced
// into its first 2 sectors (readback; no longer read at runtime).
#define KO_8P_LBA 0x18

// Upload-once dirty state: A-gap absolute (zero gap 9EED8~9EEF4, like FLAG).
// DRA keeps no BSS for this (check_dra_layout).
#define KO_KIT_STATE ((volatile u32*)(g_Pix[1] + 0x5BF0)) // (zeros in the file: every read uploads again)
#define KO_EQ_SELSIG KO_KIT_STATE[0]
#define KO_EQ_OVSIG KO_KIT_STATE[1]
#define KO_EQ_EPOCH KO_KIT_STATE[2]

// 3877: per-name draw cache. KO_EqDraw rebuilt every name's cell indexes every frame (KO_8pFind scans the whole 401-code table
// per character, twice per frame): with the equipment lower window full the loop no longer fits in a frame. The cache holds the
// last computed idx string per name (up to 10 cells + 0xFF, in a 16-byte row) and the idx byte of the space cell (+KO_EQ_SPIDX, after the last row, 0xFF =
// none: the draw advances 4 px for it), valid while the list signature (KO_EQ_SELSIG / OVSIG, which already gates the VRAM upload)
// is unchanged. It lives in RAM that the disc does not load: the new resident area's loaded part ends at 0x801F8800 (11 sectors,
// KO_ARC_SIZE), memory map 0x801F8800..0x801FAFFF is free runtime RAM (the caches below start at 0x801F9000). The equipment callers pass at most 8 names, the Korean popup up to 20 (3958); 31 rows fit.
// Set 0x000 = selector (isSel 1), set 0x200 = overview (isSel 0).
#define KO_EQ_CACHE_N 31 // 16-byte rows 0x000..0x1EF
#define KO_EQ_SPIDX 0x1F0 // the space cell's idx byte (3958: was 0xC0 = row 12's first byte)
#define KO_EQ_CACHE_SEL (g_Pix[1] + 0x5C00) // v1.6: the kit's end, zeros in the file (tools/build_komenu.sh)
#define KO_EQ_CACHE_OV (g_Pix[1] + 0x5E00)

extern void func_800F98AC(const char* str, u32 y);
extern void func_800F66BC(
    const char* str, s32 x, s32 y, MenuContext* ctx, s32 disableTexShade);
extern void MenuDrawImg(
    MenuContext* ctx, s32 x, s32 y, s32 w, u32 h, s32 u, s32 v, s32 tpage,
    s32 clut, s32 disableTexShade, s32 c);

s32 KO_8pFind(u16 code);
s32 KO_8pRow(s32 g);
void KO_8pLoad(void);
s32 KO_8pValid(void);
void KO_8pRC(s32 cell, s32* grp, s32* col, s32 isSel);
u32 KO_EqSig(const char** names, s32 count);
s32 KO_EqParseName(const char* str, s32* idx, s32 cap);
void KO_8pExpand(s32 cell, u8* dst);
void KO_8pUpload(s32* cells, s32 nCells, s32 isSel);
void KO_8pDrawIdx(const char* idx, s32 spIdx, s32 x, s32 y, MenuContext* ctx);
void KO_EqDraw(const char** names, const s32* xs, const s32* ys, s32 count,
               MenuContext* ctx, s32 isSel);

#endif
