#!/usr/bin/env python3
"""Crea D610_MF1.bin a partir del firmware oficial C 1.04 de la Nikon D610 (D610_0104.bin).

Creates D610_MF1.bin from Nikon's official D610_0104.bin. Any other file is refused.

    python3 crear_firmware.py D610_0104.bin

Este archivo no contiene firmware de Nikon: solo los 253 bytes que cambian, como diferencia con el oficial.
El codigo que se anade esta en ../codigo/d610/stub.c. Si el archivo no es exactamente el oficial, no hace nada."""
import hashlib, sys
from pathlib import Path

OFICIAL = '1154901d764d45e6f4a8037c84c4dde8fc999a9e02281b7661ef6b30c57bbbef'
MODIFICADO = 'd178526c06d4693912630249de1a3a54feb2cffd5a61d63c4ac0daa45e78979c'
CAMBIOS = [      # posicion en el archivo, y lo que se combina (XOR) con lo que hay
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

def crear(d):
    if hashlib.sha256(d).hexdigest() != OFICIAL: raise ValueError('No es el D610_0104.bin oficial de Nikon (C 1.04), o esta incompleto. No se ha creado nada. / Not Nikon\'s official file: nothing created.')
    r = bytearray(d)
    for en, x in CAMBIOS:
        for i, b in enumerate(bytes.fromhex(x)): r[en + i] ^= b
    if hashlib.sha256(r).hexdigest() != MODIFICADO: raise ValueError('El resultado no es el esperado. No se ha creado nada.')
    return bytes(r)

if __name__ == '__main__':
    if len(sys.argv) != 2: sys.exit(__doc__)
    e = Path(sys.argv[1]); s = e.with_name('D610_MF1.bin')
    if s.exists(): sys.exit('Ya existe %s: borralo antes.' % s)
    try: r = crear(e.read_bytes())
    except (OSError, ValueError) as x: sys.exit(str(x))
    s.write_bytes(r); print('Creado y comprobado / Created and checked:', s)
