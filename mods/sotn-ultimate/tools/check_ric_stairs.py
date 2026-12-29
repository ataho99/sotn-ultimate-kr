#!/usr/bin/env python3
# SPDX-License-Identifier: AGPL-3.0-or-later
"""RIC.BIN holds Richter's stairs stance (sprite 195, gen_ric_stairs.py) and not the retail sprite without its arm: every
build_assets after that tool puts the retail one back in src/ric/gen/richter.h."""
import hashlib
import subprocess
import sys

SHA = "95e194b163615cdef4514db483fea6039b921978"  # the 454 bytes of the official v1.6 (and v1.5) RIC.BIN
nm = subprocess.run(["mipsel-linux-gnu-nm", "build/us/ric.elf"], capture_output=True, text=True, check=True).stdout
a = next(int(x.split()[0], 16) & 0xFFFFFFFF for x in nm.splitlines() if x.endswith(" richter_195")) - 0x8013C000
b = open("build/us/RIC.BIN", "rb").read()[a:a + 454]
if hashlib.sha1(b).hexdigest() != SHA:
    sys.exit("FAIL RIC.BIN: sprite 195 is not the stairs stance (head %s)" % b[:4].hex())
print("OK   RIC.BIN: Richter's stairs stance")
