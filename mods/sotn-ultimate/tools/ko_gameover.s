# SPDX-License-Identifier: AGPL-3.0-or-later
# The Game Over taunt's subtitle (src/dra/game_handlers.c HandleGameOver): its strip (tools/gen_ko_gameover.py) on the last
# primitive of the list, shown while the voice plays. Lies in BIN/F_GO.BIN, which the game has just read to 0x80180000, at
# 0x7800: rows 240..255 of the letters' texture page, where the colours are loaded over them. Called uncached (no FlushCache).
    .set noreorder
    .set noat
    .text
    b     start                 # +0: a0 = the voice
    addiu $t0, $a0, -0x54D      # MOD_VO_GO_SUCCUBUS (checked by the tool)
frame:                          # +8: each frame
    lui   $t1, 0x8018
    lw    $t0, 0x7FFC($t1)      # the primitive (0 in the file: no taunt)
    lui   $t2, 0x8014
    beqz  $t0, end
    lhu   $t2, -0x6FE4($t2)     # g_PlayingXaBgmId 0x8013901C
    nop
    sltiu $t2, $t2, 1
    sll   $t2, $t2, 3           # DRAW_HIDE when no voice plays
    jr    $ra
    sh    $t2, 0x32($t0)
start:
    sltiu $t1, $t0, 8
    beqz  $t1, end
    lui   $t2, 0x8013
    lw    $t2, 0x640C($t2)      # D_8013640C
    sll   $t1, $t0, 3
    subu  $t0, $t1, $t0
    sll   $t0, $t0, 1           # * 14
    addiu $t0, $t0, 0x80
    sll   $t0, $t0, 8           # v0 << 8
    addiu $t2, $t2, 0x103
    sll   $t3, $t2, 1
    addu  $t3, $t3, $t2
    sll   $t3, $t3, 2
    addu  $t3, $t3, $t2
    sll   $t3, $t3, 2           # * sizeof(Primitive)
    lui   $t4, 0x8008
    ori   $t4, $t4, 0x6FEC      # g_PrimBuf
    addu  $t3, $t3, $t4
    lui   $t4, 0x8018
    sw    $t3, 0x7FFC($t4)
    lui   $t5, 0xB0
    sw    $t5, 0x08($t3)        # x0 y0
    ori   $t5, $t5, 0xFF
    sw    $t5, 0x14($t3)        # x1 y1
    lui   $t5, 0xBE
    sw    $t5, 0x20($t3)        # x2 y2
    ori   $t5, $t5, 0xFF
    sw    $t5, 0x2C($t3)        # x3 y3
    sw    $t0, 0x0C($t3)        # u0 v0, clut 0
    ori   $t6, $t0, 0xFF
    lui   $t7, 8
    or    $t6, $t6, $t7
    sw    $t6, 0x18($t3)        # u1 v1, tpage 8
    addiu $t0, $t0, 0xE00
    lui   $t7, 0x1FE
    or    $t7, $t7, $t0
    sw    $t7, 0x24($t3)        # u2 v2, priority
    lui   $t7, 8
    ori   $t0, $t0, 0xFF
    or    $t0, $t0, $t7
    sw    $t0, 0x30($t3)        # u3 v3, DRAW_HIDE
end:
    jr    $ra
    nop