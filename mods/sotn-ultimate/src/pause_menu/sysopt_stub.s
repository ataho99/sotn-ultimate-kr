# SPDX-License-Identifier: AGPL-3.0-or-later
# SOTN Ultimate (Korean build): the header entries of Alucard's ARC_F2 code (sysopt.c) go on to the menu file in g_Pix[1]
# (tools/build_komenu.sh), their arguments as they are, while it is there (its magic); else they do nothing (the buttons'
# value goes back as it came). KoMenuMagic: MOD_CHARMENU_MAGIC, from tools/build_sysopt.sh
    .set noreorder
    .set noat
    .text
    .globl ModSysOptBox
ModSysOptBox:
    b go
    li $11, 4
    .globl ModSysOptInput
ModSysOptInput:
    b go
    li $11, 8
    .globl ModSysOptSound
ModSysOptSound:
    li $11, 12
go:
    lui $8, %hi(g_Pix + 0x2000)
    addiu $8, $8, %lo(g_Pix + 0x2000)
    lw $9, 0($8)
    lui $10, %hi(KoMenuMagic)
    addiu $10, $10, %lo(KoMenuMagic)
    bne $9, $10, 1f
    addu $11, $11, $8
    lw $11, 0($11)
    nop
    jr $11
    nop
1:  jr $31
    move $2, $4
