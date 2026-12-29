#!/usr/bin/env python3
# SPDX-License-Identifier: AGPL-3.0-or-later
"""check_ko_infobar.py: the info bar (func_800F99B8) reads every byte that is not a letter or a space together with the next one:
a digit or a sign written as ASCII in a Korean line shows as a star and eats the character after it. Stops the build on one."""
import io, re, sys


def lines(f, what):
    s = io.open(f, encoding="utf-8").read()
    for m in re.finditer(what, s):
        t = m[1]
        b = [int(x, 16) if x else ord(y) for x, y in re.findall(r"\\x([0-9A-Fa-f]{2})|(.)", t)]
        if any(0xF0 <= x <= 0xF3 for x in b) and 0xFF not in b[-2:]:  # (0xFF ends the menu font's)
            yield s.count("\n", 0, m.start()) + 1, b


bad, n = [], 0
Q = r'"((?:[^"\\]|\\.)*)"'
for f, what in (("src/config_us.h", Q), ("src/dra/gen/us/ko_relic_str.h", r"DESC\w*[^\n\"]*" + Q),
                ("src/dra/gen/us/equipment_ko.h", r'\{(?:"(?:[^"\\]|\\.)*"|\([^"]*), ' + Q), ("src/dra/gen/us/equipment_mod_ko.h", r'\{(?:"(?:[^"\\]|\\.)*"|\([^"]*), ' + Q),
                ("src/dra/gen/us/accessories_ko.h", r'\{(?:"(?:[^"\\]|\\.)*"|\([^"]*), ' + Q), ("src/dra/gen/us/accessories_mod_ko.h", r'\{(?:"(?:[^"\\]|\\.)*"|\([^"]*), ' + Q)):
    for ln, b in lines(f, what):
        n += 1
        i = 0
        while i < len(b):
            if b[i] >= 0x80:
                i += 2
            else:
                if not (chr(b[i]).isalpha() or b[i] in (0x20, 0)):
                    bad.append("%s:%d %r" % (f, ln, chr(b[i])))
                i += 1
print("info bar: %d Korean lines, %d with an ASCII digit or sign" % (n, len(bad)))
if bad:
    print("\n".join(bad))
    sys.exit("FAIL info bar")
