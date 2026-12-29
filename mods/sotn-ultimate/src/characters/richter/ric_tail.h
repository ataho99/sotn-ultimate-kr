// SPDX-License-Identifier: AGPL-3.0-or-later
// SOTN Ultimate (Korean build): Richter's cut moves (ric_moves.c) at a fixed place after his overlay
#define MOD_RIC_TAIL_ADDR 0x80179000
#define MOD_RIC_TAIL_MAGIC 0x54434952 // 'RICT'
typedef struct {
    u32 magic;
    s32 (*moves)(s32 checks, const ModRicApi* api);
    void (*ground)(void);
    struct Primitive* (*hud)(struct Primitive* prim, struct Primitive* holder); // hud/hud_hearts.c
} ModRicTail;
#define MOD_RIC_TAIL ((ModRicTail*)MOD_RIC_TAIL_ADDR)
// the PSP Maria's (characters/maria_psp/mar2_tail.c): the hearts counter only, after her .bss
#define MOD_MAR2_TAIL_ADDR 0x80173800
#define MOD_MAR2_TAIL ((ModRicTail*)MOD_MAR2_TAIL_ADDR)
