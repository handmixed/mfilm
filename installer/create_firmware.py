#!/usr/bin/env python3
"""Creates D610_MF1.bin from Nikon's official C 1.04 firmware for the D610 (D610_0104.bin).

    python3 create_firmware.py D610_0104.bin

This file contains no Nikon firmware: only the 253 bytes that change, as a difference from the official file.
The code that is added is in ../code/d610/stub.c. Any file other than the official one is refused."""
import hashlib, sys
from pathlib import Path

OFFICIAL = '1154901d764d45e6f4a8037c84c4dde8fc999a9e02281b7661ef6b30c57bbbef'
MODIFIED = 'd178526c06d4693912630249de1a3a54feb2cffd5a61d63c4ac0daa45e78979c'
CHANGES = [      # position in the file, and what is combined (XOR) with what is there
    (0x48c8dd,
     'b0e3ea'),
    (0xb20072,
     '700fe87e607effe91c1560ee5c0474b73ffeeb0e740b5fbb74bc5dec607dff59ff175dedf9dd5fee572e0c0be9cd607e'
     '61c354e5f9eee9be3ff9607effe91c4d60ee749a57fb05b674b5740664699fff607a207e5a7f607effe91bb160ee7408'
     '74b4607effe91c1560ee745b57f40cca3ecdfb6e55de13ce607d207e5a7ffbdd607cb2b9bbce55cd1cd7607d207e5a7b'
     'fbdc55ec0cdd3fcd74de7dce57fe0ce24fdc607b207e5a7374ea5dea4e0e6daefbba5dae5fed55dc0c085fbb607d207e'
     '5a77fbdd55ed0cf5747b740e5fbef9eb607e207e5a7360ee687b747b5cfaf87e72f860dff8f4ffffc0c5a3b2b9b6b3b2'
     'd1bdb6b1ffffffff'),
    (0xc00070,
     'fa59'),
]

def create(d):
    if hashlib.sha256(d).hexdigest() != OFFICIAL: raise ValueError("This is not Nikon's official D610_0104.bin (C 1.04), or it is incomplete. Nothing was created.")
    r = bytearray(d)
    for at, x in CHANGES:
        for i, b in enumerate(bytes.fromhex(x)): r[at + i] ^= b
    if hashlib.sha256(r).hexdigest() != MODIFIED: raise ValueError('The result is not the expected one. Nothing was created.')
    return bytes(r)

if __name__ == '__main__':
    if len(sys.argv) != 2: sys.exit(__doc__)
    source = Path(sys.argv[1]); target = source.with_name('D610_MF1.bin')
    if target.exists(): sys.exit('%s already exists: delete it first.' % target)
    try: r = create(source.read_bytes())
    except (OSError, ValueError) as x: sys.exit(str(x))
    target.write_bytes(r); print('Created and checked:', target)
