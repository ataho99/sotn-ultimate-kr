#!/usr/bin/env bash
# SPDX-License-Identifier: AGPL-3.0-or-later
# The resident pack's own code (mod/korean.h KO_AREA_CODE): Richter's / the Marias' one-key moves and the subtitles
# -> build/us/mod/newarea/code.bin, linked against the built DRA's symbols (and the main exe's, config/symbols.us.txt), and
# newarea.elf, from which build_ko_area.py takes the two entries of the pack's header (AreaTick, SubCmd).
# Fails when it has a .bss (a zero static would not be cleared).
# Needs build/us/mod/sysopt/syms.txt (run build_sysopt.sh first).
if [ -f ~/.profile ]; then source ~/.profile; fi
set -euo pipefail
cd "$(dirname "$0")/../../.."
OUT=build/us/mod/newarea
mkdir -p "$OUT"
rm -f "$OUT"/*.o
CODE=$(grep -hoE "#define KO_AREA_CODE 0x[0-9A-Fa-f]+" mods/sotn-ultimate/include/mod/korean.h | awk '{print $3}')
if [ -z "$CODE" ]; then echo "FAIL newarea: KO_AREA_CODE missing in mod/korean.h"; exit 1; fi
SRCS="newarea_rm newarea_sub" # (v1.6: the rest is in ARC_F2, build_sysopt.sh, and in the menu files, build_komenu.sh)
for src in $SRCS; do
VERSION=us mipsel-linux-gnu-cpp -Iinclude -Iinclude/psxsdk -Isrc/dra -lang-c \
    -undef -Wall -fno-builtin -Dmips -D__GNUC__=2 -D__OPTIMIZE__ -D__mips__ -D__mips \
    -Dpsx -D__psx__ -D__psx -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D_LANGUAGE_C \
    -DLANGUAGE_C -DNO_LOGS -DHACKS -DUSE_INCLUDE_ASM -D_internal_version_us -DSOTN_STR ${SYSOPT_DEFS:-} \
    mods/sotn-ultimate/src/easy/$src.c | tools/sotn_str/target/release/sotn_str process --sjis |
    bin/cc1-psx-26 -G0 -w -funsigned-char -fpeephole -ffunction-cse \
        -fpcc-struct-return -fcommon -fverbose-asm -msoft-float -g -quiet \
        -mcpu=3000 -fgnu-linker -mgas -gcoff -O2 |
    bin/cmaspsx 2.34 |
    mipsel-linux-gnu-as -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections \
        -O1 -G0 -o "$OUT/$src.o"
done
OBJS=""
for src in $SRCS; do OBJS="$OBJS $OUT/$src.o"; done
: > "$OUT/syms.txt"
mipsel-linux-gnu-nm --defined-only $OBJS | awk 'NF == 3 {print $3}' | sort -u > "$OUT/defined.txt"
for s in $(mipsel-linux-gnu-nm -u $OBJS | awk 'NF == 2 {print $2}' | sort -u | grep -v -x -F -f "$OUT/defined.txt"); do
    a=""
    case "$s" in # the player overlays' own symbols (statics too): O1_ RIC.BIN, O2_ MARIA.BIN (Saturn), O3_ MARIA2.BIN (PSP)
        O1_*) a=$(mipsel-linux-gnu-nm build/us/ric.elf | awk -v s="${s#O1_}" '$3==s{print $1}') ;;
        O2_*) a=$(mipsel-linux-gnu-nm build/us/mod/mar/mar.elf | awk -v s="${s#O2_}" '$3==s{print $1}') ;;
        O3_*) a=$(mipsel-linux-gnu-nm build/us/mod/mar2/mar2.elf | awk -v s="${s#O3_}" '$3==s{print $1}') ;;
        *) a=$(mipsel-linux-gnu-nm build/us/dra.elf | awk -v s="$s" '$3==s{print $1}') ;;
    esac
    if [ -z "$a" ]; then # (main SDK functions: config/symbols.us.txt)
        a=$(awk -v s="$s" '$1==s{sub(/;/,"",$3); sub(/^0x/,"",$3); print $3}' config/symbols.us.txt)
    fi
    if [ -z "$a" ]; then # the cheats' absolute symbols (HandleDamage's entry and words, the stair branches), computed by build_sysopt.sh
        a=$(awk -v s="$s" '$1==s{sub(/;/,"",$3); sub(/^0x/,"",$3); print $3}' build/us/mod/sysopt/syms.txt)
    fi
    if [ -z "$a" ] || [ "$(echo "$a" | wc -l)" != 1 ]; then
        echo "FAIL newarea: $s not in dra.elf / symbols.us.txt / sysopt syms.txt (or not once)"; exit 1
    fi
    echo "$s = 0x$a;" >> "$OUT/syms.txt"
done
cat > "$OUT/newarea.ld" <<EOF
SECTIONS {
    . = $CODE;
    .text : { *(.text) }
    .rodata : { *(.rodata*) *(.rdata) }
    .data : { *(.data) *(.sdata) }
    .bss : { *(.bss) *(.sbss) *(COMMON) }
    /DISCARD/ : { *(.reginfo) *(.pdr) *(.mdebug*) *(.comment) *(.gnu*) *(.MIPS*) }
}
EOF
mipsel-linux-gnu-ld -nostdlib --no-check-sections -Map "$OUT/newarea.map" \
    -T "$OUT/newarea.ld" -T config/undefined_syms.us.txt -T "$OUT/syms.txt" \
    -o "$OUT/newarea.elf" $OBJS
sz=$(mipsel-linux-gnu-objdump -h "$OUT/newarea.elf" | awk '$2==".bss"{print $3}')
if [ -n "$sz" ] && [ $((16#$sz)) -ne 0 ]; then
    echo "FAIL newarea: .bss is not empty (no statics here: the state is ARC_F2's)"; exit 1
fi
ent() { mipsel-linux-gnu-nm "$OUT/newarea.elf" | awk -v s="$1" '$3==s{print $1}'; }
E_TICK=$(ent AreaTick); E_SUB=$(ent SubCmd)
for e in "$E_TICK" "$E_SUB"; do
    if [ -z "$e" ]; then echo "FAIL newarea: an entry (AreaTick / SubCmd) is missing"; exit 1; fi
done
mipsel-linux-gnu-objcopy -O binary -j .text -j .rodata -j .data "$OUT/newarea.elf" "$OUT/code.bin"
echo "newarea: code $(stat -c %s "$OUT/code.bin") B at $CODE, $(wc -l < "$OUT/syms.txt") DRA/exe symbols"
