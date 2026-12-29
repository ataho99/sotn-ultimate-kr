// SPDX-License-Identifier: AGPL-3.0-or-later
// SOTN Ultimate (Korean build): Richter's / the Marias' pose in Dracula's intro (dracula_intro.c), after the one stage that needs
// it, RBO6 (tools/build_ko_song.sh); src/easy/newarea_sub.c SongRun calls it every frame of play there
#include <game.h>
s32 KneelTick(void);
__asm__(".section .songhead,\"a\"\n"
        ".word 0x474E4F53\n" // KO_SONG_MAGIC
        ".word KneelTick\n"
        ".text\n");
#include "dracula_intro.c"

s32 KneelTick(void) {
    ModRbo6Kneel();
    return 0; // (no song line is up)
}
