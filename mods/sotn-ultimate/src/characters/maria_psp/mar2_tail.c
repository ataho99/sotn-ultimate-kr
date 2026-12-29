// SPDX-License-Identifier: AGPL-3.0-or-later
// SOTN Ultimate (Korean build): the PSP Maria's hearts counter (hud/hud_hearts.c), at the end of her file (tools/build_ric_tail.sh)
__asm__(".section .songhead,\"a\"\n"
        ".word 0x54434952\n" // MOD_RIC_TAIL_MAGIC
        ".word 0\n"
        ".word 0\n"
        ".word ModResHudHearts\n"
        ".text\n");
#define HUD_TAIL
#include "../../hud/hud_hearts.c"
