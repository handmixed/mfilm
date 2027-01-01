"""MFXMP.BIN: every film's XMP in one file. mkpack.py FILMOS XMPDIR OUT
big-endian: "MFXP", count, then for each film: offset, size, key[24]; then the files"""
import sys,struct
from pathlib import Path
F=Path(sys.argv[1]).resolve(); sys.path[:0]=[str(F/'tools'),str(F.parent/'films')]
import genfilms
b=genfilms.builtin_keys(); keys=b+[k for k in genfilms.FILMS if k not in b]
h=struct.pack('>4sI',b'MFXP',len(keys)); at=8+32*len(keys); body=b''
for i,k in enumerate(keys):
    d=(Path(sys.argv[2])/('%02d.XMP'%i)).read_bytes(); assert len(k)<24; h+=struct.pack('>II24s',at+len(body),len(d),k.encode()); body+=d
open(sys.argv[3],'wb').write(h+body); print(len(keys),len(h+body))
