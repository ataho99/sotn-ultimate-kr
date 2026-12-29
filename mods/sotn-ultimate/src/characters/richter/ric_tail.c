// SPDX-License-Identifier: AGPL-3.0-or-later
// SOTN Ultimate (Korean build): Richter's cut moves (ric_moves.c), at the end of his files (tools/build_ric_tail.sh)
__asm__(".section .songhead,\"a\"\n"
        ".word 0x54434952\n" // MOD_RIC_TAIL_MAGIC
        ".word ModRicMoves\n"
        ".word ModRicGroundKick\n"
        ".word ModResHudHearts\n"
        ".text\n");
#define RIC_TAIL
#include "ric_moves.c"
#define HUD_TAIL
#include "../../hud/hud_hearts.c"
