#!/usr/bin/env bash
# SPDX-License-Identifier: AGPL-3.0-or-later
# SOTN Ultimate (Korean build): Richter's cut moves (src/characters/richter/ric_tail.c) at MOD_RIC_TAIL_ADDR, put after his overlay
# in RIC.BIN and RIC2.BIN (the same code, another sheet). Again after either file is made again; --check: they hold it
set -euo pipefail
cd "$(dirname "$0")/../../.."
OUT=build/us/mod/rictail
mkdir -p "$OUT"
C=mods/sotn-ultimate/src/characters/richter
AT=$(grep -oE "#define MOD_RIC_TAIL_ADDR 0x[0-9A-Fa-f]+" $C/ric_tail.h | awk '{print $3}')
AT2=$(grep -oE "#define MOD_MAR2_TAIL_ADDR 0x[0-9A-Fa-f]+" $C/ric_tail.h | awk '{print $3}')
make_tail() { # name address source
    VERSION=us mipsel-linux-gnu-cpp -Iinclude -Iinclude/psxsdk -Isrc/dra -lang-c \
        -undef -Wall -fno-builtin -Dmips -D__GNUC__=2 -D__OPTIMIZE__ -D__mips__ -D__mips \
        -Dpsx -D__psx__ -D__psx -D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D_LANGUAGE_C \
        -DLANGUAGE_C -DNO_LOGS -DHACKS -DUSE_INCLUDE_ASM -D_internal_version_us -DSOTN_STR \
        "$3" | tools/sotn_str/target/release/sotn_str process --sjis |
        bin/cc1-psx-26 -G0 -w -funsigned-char -fpeephole -ffunction-cse \
            -fpcc-struct-return -fcommon -fverbose-asm -msoft-float -g -quiet \
            -mcpu=3000 -fgnu-linker -mgas -gcoff -O2 |
        bin/cmaspsx 2.34 |
        mipsel-linux-gnu-as -Iinclude -march=r3000 -mtune=r3000 -no-pad-sections -O1 -G0 -o "$OUT/$1.o"
    : > "$OUT/$1_syms.txt"
    for s in $(mipsel-linux-gnu-nm -u "$OUT/$1.o" | awk 'NF == 2 {print $2}' | sort -u); do
        a=""
        case "$s" in O1_*) a=$(mipsel-linux-gnu-nm build/us/ric.elf | awk -v s="${s#O1_}" '$3==s{print $1}') ;; esac # (his overlay's own)
        if [ -z "$a" ]; then a=$(mipsel-linux-gnu-nm build/us/dra.elf | awk -v s="$s" '$3==s{print $1}'); fi
        if [ -z "$a" ]; then a=$(awk -v s="$s" '$1==s{sub(/;/,"",$3); sub(/^0x/,"",$3); print $3}' config/symbols.us.txt); fi
        if [ -z "$a" ] || [ "$(echo "$a" | wc -l)" != 1 ]; then echo "FAIL ric tail: $s not found (or not once)"; exit 1; fi
        echo "$s = 0x$a;" >> "$OUT/$1_syms.txt"
    done
    cat > "$OUT/$1.ld" <<EOF
SECTIONS {
    .tail $2 : SUBALIGN(4) { *(.songhead) *(.text) *(.rodata*) *(.rdata) *(.data) *(.sdata) }
    .bss : { *(.bss) *(.sbss) *(COMMON) }
    /DISCARD/ : { *(.reginfo) *(.pdr) *(.mdebug*) *(.comment) *(.gnu*) *(.MIPS*) }
}
EOF
    mipsel-linux-gnu-ld -nostdlib --no-check-sections -Map "$OUT/$1.map" -T "$OUT/$1.ld" -T "$OUT/$1_syms.txt" -o "$OUT/$1.elf" "$OUT/$1.o"
    z=$(mipsel-linux-gnu-objdump -h "$OUT/$1.elf" | awk '$2==".bss"{print $3}')
    if [ -n "$z" ] && [ $((16#$z)) -ne 0 ]; then echo "FAIL ric tail: it has a .bss"; exit 1; fi
    mipsel-linux-gnu-objcopy -O binary -j .tail "$OUT/$1.elf" "$OUT/$1.bin"
}
if [ "${1:-}" != --check ]; then
    make_tail tail "$AT" $C/ric_tail.c
    make_tail tail2 "$AT2" mods/sotn-ultimate/src/characters/maria_psp/mar2_tail.c
fi
python3 - "$AT" "${1:-}" "$AT2" <<'PYEOF'
import os, subprocess, sys
at = int(sys.argv[1], 16) - 0x8013C000
t = open('build/us/mod/rictail/tail.bin', 'rb').read()
h = subprocess.run(['mipsel-linux-gnu-objdump', '-h', 'build/us/ric.elf'], capture_output=True, text=True, check=True).stdout
n = max(int(q[3], 16) + int(q[2], 16) for q in (l.split() for l in h.splitlines()) if len(q) > 5 and q[0].isdigit() and q[1].startswith('.ric')) - 0x8013C000
if n > at or at + len(t) > 0x44000:
    sys.exit('FAIL ric tail: his overlay ends at 0x%X, the tail %d B at 0x%X' % (0x8013C000 + n, len(t), 0x8013C000 + at))
for p in ('build/us/RIC.BIN', 'build/us/RIC2.BIN'):
    if not os.path.exists(p):
        continue
    d = open(p, 'rb').read()
    w = d[:n].ljust(at, b'\0') + t
    if d == w:
        continue
    if sys.argv[2] == '--check':
        sys.exit('FAIL ric tail: %s does not hold it' % p)
    if len(d) not in (n, len(w)) and any(d[n:at]):
        sys.exit('FAIL ric tail: %s is %d B, his overlay %d' % (p, len(d), n))
    open(p, 'wb').write(w)
# the PSP Maria's, after her .bss (which her own init clears)
p = 'build/us/MARIA2.BIN'
if os.path.exists(p) and os.path.exists('build/us/mod/mar2/mar2.elf'):
    sy = {l.split()[2]: int(l.split()[0], 16) for l in subprocess.run(['mipsel-linux-gnu-nm', 'build/us/mod/mar2/mar2.elf'], capture_output=True, text=True, check=True).stdout.splitlines() if len(l.split()) == 3}
    at2, t2 = int(sys.argv[3], 16) - 0x8013C000, open('build/us/mod/rictail/tail2.bin', 'rb').read()
    m = sy['end'] - 0x8013C000
    if sy['mar2_bss_end'] - 0x8013C000 > at2 or at2 + len(t2) > 0x44000 or at2 % 2048 or len(t2) > 2048:
        sys.exit('FAIL ric tail: the PSP Maria ends at 0x%X, the tail %d B at 0x%X' % (sy['mar2_bss_end'], len(t2), 0x8013C000 + at2))
    d = open(p, 'rb').read()
    w = d[:m].ljust(at2, b'\0') + t2
    if d != w:
        if sys.argv[2] == '--check':
            sys.exit('FAIL ric tail: %s does not hold it' % p)
        if len(d) not in (m, len(w)) and any(d[m:at2]):
            sys.exit('FAIL ric tail: %s is %d B, her overlay %d' % (p, len(d), m))
        open(p, 'wb').write(w)
    print('ric tail: the PSP Maria: %d B at 0x%X' % (len(t2), 0x8013C000 + at2))
print('ric tail: %d B at 0x%X, his overlay ends at 0x%X' % (len(t), 0x8013C000 + at, 0x8013C000 + n))
PYEOF
