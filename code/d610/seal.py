import struct,sys
b=bytearray(open(sys.argv[1],'rb').read()); assert len(b)%4==0
s=0
for w, in struct.iter_unpack('>I',b[12:]): s=(((s<<1)|(s>>31))+w)&0xffffffff
b[4:12]=struct.pack('>II',len(b),s); open(sys.argv[2],'wb').write(b)
