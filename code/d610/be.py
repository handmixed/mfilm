# M-Film's own card files, their numbers turned round for the D610's processor (big-endian).
# usage: be.py FOSFONT.BIN FOSFILMS.BIN ES.BIN outdir
import struct,sys
g=lambda b,o:struct.unpack_from('<I',b,o)[0]
def swap(b,o,n,k):
    for i in range(o,o+n*k,k): b[i:i+k]=b[i:i+k][::-1]
f=bytearray(open(sys.argv[1],'rb').read()); at=12
for i in range(g(f,8)):
    nb,ng,nk=g(f,at),g(f,at+4),g(f,at+8); at+=20+((nb+3)&~3)
    for j in range(ng): swap(f,at+j*8,1,2); swap(f,at+j*8+6,1,2)
    at+=ng*8+256+((nk*3+3)&~3)
assert at==len(f)
m=bytearray(open(sys.argv[2],'rb').read()); rs=m[6]|m[7]<<8; n=m[8]|m[9]<<8; assert len(m)==12+n*rs
H=16+16+24+8+48+24; L=H+40+4+4; LAB=2+10+20+14+8+18; look=(L+LAB+3)&~3
print('films',n,'record',rs,'look at',L+LAB,'bytes left',rs-L-LAB)
assert (rs-L-LAB)%4==0
for i in range(n):
    o=12+i*rs; swap(m,o+H,10,4); swap(m,o+H+44,1,4); swap(m,o+L+LAB,(rs-L-LAB)//4,4)
e=bytearray(open(sys.argv[3],'rb').read())
assert g(e,8)==len(e)
def fnv(b):
    h=2166136261
    for c in b: h=((h^c)*16777619)&0xffffffff
    return h
assert g(e,12)==fnv(e[16:])
fonts=(g(e,24)-44)//20 if g(e,24)<44+20*12 else 4
H=[[g(e,44+i*20+4*k) for k in range(5)] for i in range(int(sys.argv[5]))]
swap(e,g(e,24),g(e,20)*2,4); swap(e,g(e,36),g(e,40),4)
seen=set()
for n,c,gl,_,_ in H:
    if n and c not in seen: swap(e,c,n,2); seen.add(c)
    if n and gl not in seen:
        seen.add(gl)
        for j in range(n): swap(e,gl+j*12,1,4); swap(e,gl+j*12+8,1,2)
e[12:16]=struct.pack('<I',fnv(e[16:])); open(sys.argv[4]+'/ES.BIN','wb').write(e)
open(sys.argv[4]+'/FOSFONT.BIN','wb').write(f); open(sys.argv[4]+'/FOSFILMS.BIN','wb').write(m)
