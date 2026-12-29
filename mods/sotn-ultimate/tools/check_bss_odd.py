#!/usr/bin/env python3
# SPDX-License-Identifier: AGPL-3.0-or-later
"""check_bss_odd.py: the overlays' BSS is packed without alignment, so a one-byte variable of ours moves everything after it to odd
addresses, and the first word or half word written there hangs the game (LIB's Tactics list, 2026-12-25). Stops when a BSS symbol
with room for more than a byte is at an odd address."""
import glob, os, re, subprocess, sys

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../.."))


def known(n):
    """a retail byte: named by its own (odd) address, or one of the SDK's / the draw buffers' byte fields"""
    m = re.match(r"D_(?:us_)?(8[0-9A-F]{7})$", n)
    return bool(m and int(m[1], 16) & 1) or n.startswith(("_svm_", "g_GpuBuffers_"))


SKIP = re.compile(r"LM\d|L\d|\$|\.|gcc2|__gnu|__pad")


def odd(p):
    s = []
    for l in subprocess.run(["mipsel-linux-gnu-nm", "-n", p], capture_output=True, text=True).stdout.splitlines():
        q = l.split()
        if len(q) == 3:
            s.append((int(q[0], 16) & 0xFFFFFFFF, q[2]))
    i = [k for k, (a, n) in enumerate(s) if n.endswith("_BSS_START")]
    if not i:
        return []
    end = [a for a, n in s if n.endswith("_BSS_END")]
    t = [(a, n) for a, n in s[i[0]:] if not end or a <= end[0]]
    r = []
    for k, (a, n) in enumerate(t):
        nx = next((b for b, _ in t[k + 1:] if b > a), a)
        if a & 1 and nx - a >= 2 and not SKIP.match(n) and not re.search(r"_(START|END|SIZE)$", n):
            r.append("%s 0x%08X" % (n, a))
    return r


def main():
    bad, n = [], 0
    for p in sorted(glob.glob("build/us/st*.elf") + glob.glob("build/us/bo*.elf") + glob.glob("build/us/*.elf")):
        n += 1
        for x in odd(p):
            if not known(x.split()[0]):
                bad.append(os.path.basename(p) + " " + x)
    bad = sorted(set(bad))
    if sys.argv[1:] == ["--list"]:
        print("\n".join(bad))
        return
    if bad:
        sys.exit("FAIL bss: at an odd address: " + ", ".join(bad))
    print("OK   bss: no word or half word at an odd address (%d files)" % n)


main()
