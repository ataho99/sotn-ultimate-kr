#!/usr/bin/env bash
# SPDX-License-Identifier: AGPL-3.0-or-later
# SOTN Ultimate (Korean build): the pause menu files, one per character, each read whole when the menu opens
# (src/pause_menu/menu_mod_charmenu.h) and again after the Bestiary (exit.c). A file, MOD_KOMENU_READ bytes, goes to
# g_Pix[0] + 0xC00 .. the end of g_Pix[3]:
#   +0       the portrait (Richter, the Marias), sent to the VRAM at once
#   +0x1400  = g_Pix[1]: the menu's own code (Alucard: sysopt.c's menu half and the cheats' actions, linked here;
#            Richter / the Marias: build_charmenu.sh), up to MOD_KIT_OFF
#   +MOD_KIT_OFF  the kit (src/pause_menu/ko_kit.c), the same bytes in the three
# Run after build_sysopt.sh, build_charmenu.sh (both) and ko_glyph_banks.py. --append: puts them at ARC_F2.BIN's end.
set -euo pipefail
cd "$(dirname "$0")/../../.."
OUT=build/us/mod/komenu
mkdir -p "$OUT"
H=mods/sotn-ultimate/include/mod
val() { grep -hoE "#define $1 (0x[0-9A-Fa-f]+|[0-9]+)" $H/*.h | awk '{print $3}' | head -1; }
PIX=$((16#$(mipsel-linux-gnu-nm build/us/dra.elf | awk '$3=="g_Pix"{print $1}')))
P1=$((PIX + 0x2000))
KIT_OFF=$(($(val MOD_KIT_OFF))); POR=$(($(val MOD_KOMENU_POR))); READ=$(($(val MOD_KOMENU_READ))); ORDER=$(($(val MOD_ALU_ORDER)))
KIT=$((P1 + KIT_OFF)); STATE=$((P1 + 0x5BF0))
cc_ko() { # source object [defs]: the mod code's pipeline
    VERSION=us mipsel-linux-gnu-cpp -Iinclude -Iinclude/psxsdk -Isrc/dra -lang-c \
        -undef -Wall -fno-builtin -Dmips -D__GNUC__=2 -D__OPTIMIZE__ -D__mips__ -D__mips \
        -Dpsx -D__psx__ -D__psx -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D_LANGUAGE_C \
        -DLANGUAGE_C -DNO_LOGS -DHACKS -DUSE_INCLUDE_ASM -D_internal_version_us -DSOTN_STR "${@:3}" \
        "$1" | tools/sotn_str/target/release/sotn_str process --sjis |
        bin/cc1-psx-26 -G0 -w -funsigned-char -fpeephole -ffunction-cse \
            -fpcc-struct-return -fcommon -fverbose-asm -msoft-float -g -quiet \
            -mcpu=3000 -fgnu-linker -mgas -gcoff -O2 |
        bin/cmaspsx 2.34 |
        mipsel-linux-gnu-as -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections \
            -O1 -G0 -o "$2"
}

syms() { # out-file objects...: every symbol they leave undefined, from $PRE (an elf, first), dra.elf, then the SDK's
    local out=$1; shift
    : > "$out"
    mipsel-linux-gnu-nm --defined-only "$@" | awk 'NF == 3 {print $3}' | sort -u > "$out.def"
    for s in $(mipsel-linux-gnu-nm -u "$@" | awk 'NF == 2 {print $2}' | sort -u | grep -v -x -F -f "$out.def"); do
        a=""
        if [ -n "${PRE:-}" ]; then a=$(mipsel-linux-gnu-nm "$PRE" | awk -v s="$s" '$3==s{print $1}'); fi
        if [ -z "$a" ]; then a=$(mipsel-linux-gnu-nm build/us/dra.elf | awk -v s="$s" '$3==s{print $1}'); fi
        if [ -z "$a" ]; then a=$(awk -v s="$s" '$1==s{sub(/;/,"",$3); sub(/^0x/,"",$3); print $3}' config/symbols.us.txt); fi
        if [ -z "$a" ] || [ "$(echo "$a" | wc -l)" != 1 ]; then echo "FAIL komenu: $s not found (or not once)" >&2; exit 1; fi
        echo "$s = 0x$a;" >> "$out"
    done
}
nobss() { # elf
    local z
    for sec in .bss; do
        z=$(mipsel-linux-gnu-objdump -h "$1" | awk -v s="$sec" '$2==s{print $3}')
        if [ -n "$z" ] && [ $((16#$z)) -ne 0 ]; then echo "FAIL komenu: $1 has a $sec"; exit 1; fi
    done
}
# ---- the kit
EQ=mods/sotn-ultimate/src/pause_menu
for t in ko_kit eq_sel eq_ov eq_core; do cc_ko $EQ/$t.c "$OUT/$t.o" -DMOD_KO -DMOD_KO_EQUIP; done
cc_ko mods/sotn-ultimate/src/easy/ko_opt.c "$OUT/ko_opt.o" ${SYSOPT_DEFS:-}
KOBJ="$OUT/ko_kit.o $OUT/eq_sel.o $OUT/eq_ov.o $OUT/eq_core.o $OUT/ko_opt.o"
syms "$OUT/kit_syms.txt" $KOBJ
python3 - "$OUT/kit_data.bin" <<'PYEOF'
import os, sys
W = os.environ['KO_WK']
s1 = bytes.fromhex('f080f05ef046f067f052f141f1ab f081f0abf1ccf0a9f0b0f0caf071f077f0c5f066f2d2 00 0001ff0203ff040502ff0607ff 080904ff0a0bff0c0dff101112ff1312ff'.replace(' ', ''))
s2 = open(W + '/P4시험/ko_sheet2.bin', 'rb').read()
bank = open('build/us/mod/kobank/menu.bin', 'rb').read()
assert len(s1) == 67 and len(s2) == 84 and bank[:2] == b'KG', (len(s1), len(s2), bank[:2])
d = s1 + bytes(1) + s2 + bank
open(sys.argv[1], 'wb').write(d + bytes(-len(d) % 4))
PYEOF
(cd "$OUT" && mipsel-linux-gnu-ld -r -b binary -o kit_data.o kit_data.bin)
cat > "$OUT/kit.ld" <<EOF
SECTIONS {
    .kit $(printf 0x%X $KIT) : SUBALIGN(4) { $OUT/ko_kit.o(.kithead) $OUT/kit_data.o(.data) *(.text) *(.rodata*) *(.rdata) *(.data) *(.sdata) }
    .bss : { *(.bss) *(.sbss) *(COMMON) }
    /DISCARD/ : { *(.reginfo) *(.pdr) *(.mdebug*) *(.comment) *(.gnu*) *(.MIPS*) }
}
EOF
mipsel-linux-gnu-ld -nostdlib --no-check-sections -Map "$OUT/kit.map" -T "$OUT/kit.ld" -T "$OUT/kit_syms.txt" -o "$OUT/kit.elf" $KOBJ "$OUT/kit_data.o"
nobss "$OUT/kit.elf"
mipsel-linux-gnu-objcopy -O binary -j .kit "$OUT/kit.elf" "$OUT/kit.bin"
# ---- Alucard's
PRE=build/us/mod/sysopt/sysopt.elf
cc_ko $EQ/sysopt.c "$OUT/alu.o" ${SYSOPT_DEFS:-} -DSYSOPT_PACK
cc_ko mods/sotn-ultimate/src/easy/newarea_act.c "$OUT/act.o" ${SYSOPT_DEFS:-}
syms "$OUT/alu_syms.txt" "$OUT/alu.o" "$OUT/act.o"
cat > "$OUT/alu.ld" <<EOF
SECTIONS {
    .alu $(printf 0x%X $P1) : SUBALIGN(4) { $OUT/alu.o(.text) *(.text) *(.rodata*) *(.rdata) *(.data) *(.sdata) }
    .bss : { *(.bss) *(.sbss) *(COMMON) }
    /DISCARD/ : { *(.reginfo) *(.pdr) *(.mdebug*) *(.comment) *(.gnu*) *(.MIPS*) }
}
EOF
mipsel-linux-gnu-ld -nostdlib --no-check-sections -Map "$OUT/alu.map" -T "$OUT/alu.ld" -T "$OUT/alu_syms.txt" -o "$OUT/alu.elf" "$OUT/alu.o" "$OUT/act.o"
nobss "$OUT/alu.elf"
mipsel-linux-gnu-objcopy -O binary -j .alu "$OUT/alu.elf" "$OUT/alu.bin"
# ---- Alucard's once more, for the stages (mod/korean.h MOD_KOSTAGE_MAGIC)
python3 - "$OUT" "$(($(val MOD_KOSTAGE_MAGIC)))" <<'PYEOF'
import struct, sys
o = sys.argv[1]; c, k = (open(o + n, 'rb').read() for n in ('/alu.bin', '/kit.bin'))
c += bytes(-len(c) % 4); k += bytes(-len(k) % 4)
open(o + '/alucard_stage.bin', 'wb').write(struct.pack('<IHH', int(sys.argv[2]), len(c), len(k)) + c + k)
print('komenu: %d bytes for a stage' % (8 + len(c) + len(k)))
PYEOF
if [ "${1:-}" = --alu ]; then exit 0; fi
# ---- put together
python3 - "$P1" "$KIT_OFF" "$POR" "$READ" "$ORDER" "$(($(val MOD_CHARMENU_MAGIC)))" "$(($(val MOD_KIT_MAGIC)))" "$(($(val MOD_KOMENU_SECTORS)))" <<'PYEOF'
import struct, sys
p1, kitoff, por, read, order, magic, kmagic, secs = map(int, sys.argv[1:])
O = 'build/us/mod/komenu/'; C = 'build/us/mod/charmenu/'
rd = lambda p: open(p, 'rb').read()
kit = rd(O + 'kit.bin')
state = 0x5BF0 # ko_equip.h KO_KIT_STATE: zeros from here on
assert read == por + 0x6000 and read <= secs * 2048
assert kitoff + len(kit) <= state, 'FAIL komenu: the kit is %d bytes over' % (kitoff + len(kit) - state)
h = struct.unpack_from('<6I', kit, 0)
assert h[0] == kmagic and all(p1 + kitoff < x < p1 + kitoff + len(kit) for x in h[1:]), [hex(x) for x in h]
for nm, code, pic, lim in (('alucard', rd(O + 'alu.bin'), b'', order), ('richter', rd(C + 'charmenu_ric.bin'), rd(C + 'charmenu_ric_por.bin'), kitoff), ('maria', rd(C + 'charmenu_maria.bin'), rd(C + 'charmenu_maria_por.bin'), kitoff)):
    assert len(pic) <= por and len(code) <= lim, ('FAIL komenu', nm, len(pic), len(code), lim)
    assert struct.unpack_from('<I', code, 0)[0] == magic, nm
    f = pic.ljust(por, bytes(1)) + code.ljust(kitoff, bytes(1)) + kit
    open(O + nm + '.bin', 'wb').write(f.ljust(secs * 2048, bytes(1)))
    print('komenu: %-8s code %5d of %5d (%d free), portrait %d of %d' % (nm, len(code), lim, lim - len(code), len(pic), por))
print('komenu: kit %d of %d (%d free)' % (len(kit), state - kitoff, state - kitoff - len(kit)))
PYEOF
if [ "${1:-}" = --append ]; then
    AT=$(( $(($(val MOD_ARC_F_LEN))) / 2048 + $(val MOD_KOMENU_AT) ))
    if [ "$(stat -c %s build/us/ARC_F2.BIN)" -ne $((AT * 2048)) ]; then
        echo "FAIL komenu: ARC_F2.BIN ends at sector $(($(stat -c %s build/us/ARC_F2.BIN) / 2048)), the menu files are read from $AT: set MOD_KOMENU_AT" >&2; exit 1
    fi
    cat "$OUT/alucard.bin" "$OUT/richter.bin" "$OUT/maria.bin" >> build/us/ARC_F2.BIN
fi
