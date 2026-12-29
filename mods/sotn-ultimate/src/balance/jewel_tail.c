// SPDX-License-Identifier: AGPL-3.0-or-later
// SOTN Ultimate (Korean build): the Jewel Sword room for Richter and the Marias (jewel.c), with the three stages that have it: NO3, NP3,
// RNO3 (tools/build_ko_song.sh); src/easy/newarea_sub.c SongRun calls it every frame of play there
#include <game.h>
s32 JewelTick(void);
__asm__(".section .songhead,\"a\"\n"
        ".word 0x474E4F53\n" // KO_SONG_MAGIC
        ".word JewelTick\n"
        ".text\n");
#include "jewel.c"

s32 JewelTick(void) {
    ModJewelRoom();
    return 0; // (no song line is up)
}
