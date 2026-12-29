#!/usr/bin/env bash
# SPDX-License-Identifier: AGPL-3.0-or-later
# SOTN Ultimate (Korean build): the song subtitles (src/easy/newarea_song.c), linked for each stage where a song can play at the
# place right after its glyph bank (tools/ko_glyph_banks.py banks.json: "song") -> build/us/mod/kobank/song/<BIN>.bin
set -euo pipefail
cd "$(dirname "$0")/../../.."
OUT=build/us/mod/kobank/song
mkdir -p "$OUT"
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
cc_ko mods/sotn-ultimate/src/easy/newarea_song.c "$OUT/song.o"
cc_ko mods/sotn-ultimate/src/characters/shared/dracula_intro_tail.c "$OUT/kneel.o" # (RBO6's)
cc_ko mods/sotn-ultimate/src/balance/jewel_tail.c "$OUT/jewel.o" # (the Entrance's three)
: > "$OUT/syms.txt"
mipsel-linux-gnu-nm --defined-only "$OUT/song.o" "$OUT/kneel.o" "$OUT/jewel.o" | awk 'NF == 3 {print $3}' | sort -u > "$OUT/defined.txt"
for s in $(mipsel-linux-gnu-nm -u "$OUT/song.o" "$OUT/kneel.o" "$OUT/jewel.o" | awk 'NF == 2 {print $2}' | sort -u | grep -v -x -F -f "$OUT/defined.txt"); do
    a=$(mipsel-linux-gnu-nm build/us/dra.elf | awk -v s="$s" '$3==s{print $1}')
    if [ -z "$a" ]; then a=$(awk -v s="$s" '$1==s{sub(/;/,"",$3); sub(/^0x/,"",$3); print $3}' config/symbols.us.txt); fi
    if [ -z "$a" ] || [ "$(echo "$a" | wc -l)" != 1 ]; then echo "FAIL song: $s not found (or not once)"; exit 1; fi
    echo "$s = 0x$a;" >> "$OUT/syms.txt"
done
python3 -c 'import json
for n, v in json.load(open("build/us/mod/kobank/banks.json"))["stage"].items():
    if "song" in v: print(n, v["song"], v["at"], v["room"], v.get("far", "-"), v.get("obj", "song"))' > "$OUT/list.txt"
[ "$(wc -l < "$OUT/list.txt")" -ge 5 ] || { echo "FAIL song: fewer than four stages"; exit 1; }
while read -r n addr at room far obj; do
    head=""; code=$addr; # (far: a full file: its two words here, the code in the tile tables' ends)
    if [ "$far" != - ]; then head=".head $addr : { *(.songhead) }"; code=$far; fi
    cat > "$OUT/$n.ld" <<EOF
SECTIONS {
    $head
    .song $code : SUBALIGN(4) { *(.songhead) *(.text) *(.rodata*) *(.rdata) *(.data) *(.sdata) }
    .bss : { *(.bss) *(.sbss) *(COMMON) }
    /DISCARD/ : { *(.reginfo) *(.pdr) *(.mdebug*) *(.comment) *(.gnu*) *(.MIPS*) }
}
EOF
    mipsel-linux-gnu-ld -nostdlib --no-check-sections -T "$OUT/$n.ld" -T "$OUT/syms.txt" -o "$OUT/$n.elf" "$OUT/$obj.o"
    z=$(mipsel-linux-gnu-objdump -h "$OUT/$n.elf" | awk '$2==".bss"{print $3}')
    if [ -n "$z" ] && [ $((16#$z)) -ne 0 ]; then echo "FAIL song: it has a .bss"; exit 1; fi
    mipsel-linux-gnu-objcopy -O binary -j .song "$OUT/$n.elf" "$OUT/$n.bin"
    if [ "$far" != - ]; then
        mv "$OUT/$n.bin" "$OUT/${n}_far.bin"
        mipsel-linux-gnu-objcopy -O binary -j .head "$OUT/$n.elf" "$OUT/$n.bin"
        [ "$(stat -c %s "$OUT/${n}_far.bin")" -le 4056 ] || { echo "FAIL song: $n: its code does not fit"; exit 1; }
    fi
    sz=$(stat -c %s "$OUT/$n.bin")
    end=$((addr + sz))
    if [ $end -gt $((0x801E0000)) ]; then echo "FAIL song: $n ends at $(printf 0x%X $end)"; exit 1; fi
    echo "song: $n $sz B at $addr, $((0x801E0000 - end)) free after it"
done < "$OUT/list.txt"
