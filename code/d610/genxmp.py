"""M-Film's films as Camera Raw settings: the XMP that goes beside a NEF, one for each film.

    genxmp.py FILMOS OUTDIR        (FILMOS = .../ml-dev/filmos, with sim/out/tables made)

A film's colour goes in as a look with its own table (a 32 x 32 x 32 table in sRGB), the way Camera Raw keeps
a creative profile in a sidecar. Camera Raw applies it after its own default tone curve, so the table first
undoes that curve (acr3.txt, which getcurve.py makes: the DNG SDK's default curve, as RawTherapee carries it), then exposes and prints
the frame with M-Film's table for the film. Grain is Camera Raw's own, set from the film's.
Everything but the look and the grain is left as the photo was shot."""
import sys,struct,zlib,hashlib,re
from pathlib import Path
from xml.sax.saxutils import escape,quoteattr
import numpy as np
F=Path(sys.argv[1]).resolve(); sys.path[:0]=[str(F/'tools'),str(F.parent/'films')]
import genfilms; from genfilms import FILMS
import lut as L
ACR=np.loadtxt(Path(__file__).with_name('acr3.txt')); AX=np.linspace(0,1,len(ACR)); N=32
B85="0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ.-:+=^!/*?`'|()[]{}@%$#"
dec=lambda v:np.where(v<=.04045,v/12.92,((v+.055)/1.055)**2.4)
enc=lambda x:np.where(x<=.0031308,12.92*x,1.055*np.clip(x,0,None)**(1/2.4)-.055)
def tone(rgb,x,y):
    """the DNG way: the largest and the smallest go through the curve, the middle one keeps its place between them"""
    hi,lo=rgb.max(-1,keepdims=True),rgb.min(-1,keepdims=True); d=np.where(hi>lo,hi-lo,1)
    H,W=np.interp(hi,x,y),np.interp(lo,x,y); return W+(H-W)*(rgb-lo)/d
def shelf():
    b=genfilms.builtin_keys(); return b+[k for k in FILMS if k not in b]
def table(i):
    d=(F/('sim/out/tables/LOOK%02d.LUT'%i)).read_bytes(); assert d[:4]==b'FOL1' and len(d)==8+33**3*3
    return np.frombuffer(d,np.uint8,offset=8).reshape(33,33,33,3).astype(np.float32)/255      # [b][g][r]
def film(t,lin):
    c=np.clip(L.encode(lin,'cineon'),0,1)*32; i=np.minimum(c.astype(int),31); f=c-i; o=0
    for k in range(8):
        a=[(k>>n)&1 for n in range(3)]; w=1
        for n in range(3): w=w*(f[...,n] if a[n] else 1-f[...,n])
        o=o+w[...,None]*t[i[...,2]+a[2],i[...,1]+a[1],i[...,0]+a[0]]
    return o
def look(t,ev,v):      # v: the picture as Camera Raw has it, sRGB
    return film(t,tone(dec(v),ACR,AX)*2.0**ev)
def pack(raw):
    b=struct.pack('<I',len(raw))+zlib.compress(raw,9); o=[]
    for s in range(0,len(b),4):
        c=b[s:s+4]; v=int.from_bytes(c,'little')
        for _ in range(len(c)+1): v,d=divmod(v,85); o.append(B85[d])
    return ''.join(o)
def big(t,ev):
    a=(np.arange(N)*65535+(N>>1))//(N-1); g=np.stack(np.meshgrid(a,a,a,indexing='ij'),-1)       # [r][g][b]
    s=(np.rint(np.clip(look(t,ev,g/65535.),0,1)*1023).astype(int)*65535+511)//1023              # ten bits: the film's table has eight
    raw=struct.pack('<4I',1,1,3,N)+((s-g)&0xffff).astype('<u2').tobytes()+struct.pack('<3I2d',0,1,0,0.,2.)
    return raw,hashlib.md5(raw).hexdigest().upper()
SEQ=lambda name,p:'<crs:%s><rdf:Seq>%s</rdf:Seq></crs:%s>\n'%(name,''.join('<rdf:li>%d, %d</rdf:li>'%q for q in p),name)
LIN=[(0,0),(255,255)]
def alt(n,s): return '<crs:%s><rdf:Alt><rdf:li xml:lang="x-default">%s</rdf:li></rdf:Alt></crs:%s>\n'%(n,escape(s),n)
def xmp(key,t,ev,grain,size,name,curves=False):
    raw,h=big(t,ev); a={'Version':'15.0','ProcessVersion':'11.0','WhiteBalance':'As Shot','CameraProfile':'Adobe Standard','ConvertToGrayscale':'False'}
    if grain: a.update(GrainAmount=grain,GrainSize=size,GrainFrequency=50)
    if curves:
        x=np.array([0,12,25,40,58,78,100,125,150,175,200,225,240,255]); g=look(t,ev,np.repeat(x[:,None]/255.,3,1)); c=np.rint(np.clip(g,0,1)*255).astype(int)
        rng=np.random.default_rng(1); v=rng.uniform(.15,.85,(4000,3)); p=look(t,ev,v); q=np.stack([np.interp(v[:,k],x/255,c[:,k]/255) for k in range(3)],1)
        ch=lambda z:(z.max(1)-z.min(1)).mean(); a['Saturation']=int(np.clip(round(100*(ch(p)/ch(q)-1)),-100,60)); a['ToneCurveName2012']='Custom'
    else: a['ToneCurveName2012']='Linear'; a['Table_'+h]=pack(raw)
    a.update(HasSettings='True',HasCrop='False',AlreadyApplied='False')
    o='<?xpacket begin="\ufeff" id="W5M0MpCehiHzreSzNTczkc9d"?>\n<x:xmpmeta xmlns:x="adobe:ns:meta/" x:xmptk="M-Film">\n <rdf:RDF xmlns:rdf="http://www.w3.org/1999/02/22-rdf-syntax-ns#">\n  <rdf:Description rdf:about=""\n    xmlns:photoshop="http://ns.adobe.com/photoshop/1.0/"\n    xmlns:dc="http://purl.org/dc/elements/1.1/"\n    xmlns:crs="http://ns.adobe.com/camera-raw-settings/1.0/"\n   photoshop:SidecarForExtension="NEF"\n   dc:format="image/x-nikon-nef"'
    o+=''.join('\n   crs:%s=%s'%(k,quoteattr(str(v))) for k,v in a.items())+'>\n'
    if curves:
        o+=SEQ('ToneCurvePV2012',LIN)+''.join(SEQ('ToneCurvePV2012'+n,[(int(X),int(Y)) for X,Y in zip(x,c[:,k])]) for k,n in enumerate(('Red','Green','Blue')))
    else:
        u=hashlib.md5(('M-Film '+key+h).encode()).hexdigest().upper()
        o+=''.join(SEQ('ToneCurvePV2012'+n,LIN) for n in ('','Red','Green','Blue'))
        o+='<crs:Look>\n<rdf:Description\n crs:Name=%s\n crs:Amount="1"\n crs:UUID="%s"\n crs:SupportsAmount="true"\n crs:SupportsMonochrome="false"\n crs:SupportsOutputReferred="false"\n crs:Copyright="M-Film, CC BY-SA 4.0">\n%s<crs:Parameters>\n<rdf:Description\n crs:Version="15.0"\n crs:ProcessVersion="11.0"\n crs:ConvertToGrayscale="False"\n crs:CameraProfile="Adobe Standard"\n crs:RGBTable="%s"/>\n</crs:Parameters>\n</rdf:Description>\n</crs:Look>\n'%(quoteattr('M-Film '+name),u,alt('Group','M-Film'),h)
    return (o+'  </rdf:Description>\n </rdf:RDF>\n</x:xmpmeta>\n<?xpacket end="w"?>\n').encode()
def params(key):
    f=FILMS[key]; b=genfilms.look_bytes(f); fl=struct.unpack('<%df'%(len(b)//4),b); return f,fl
def facts(key):
    """the film's exposure and grain, from the look the camera develops with (struct fos_look, from balance on)"""
    f,fl=params(key); ev=fl[2]; g,s=fl[-6],fl[-5]
    return ev,int(np.clip(round(g*1500),0,60)),int(np.clip(round(25*s),10,60)),f
if __name__=='__main__':
    out=Path(sys.argv[2]); keys=shelf(); total=0
    for i,k in enumerate(keys):
        ev,g,s,f=facts(k); d=xmp(k,table(i),ev,g,s,f.get('name',k)); (out/('%02d.XMP'%i)).write_bytes(d); total+=len(d)
        if i<9 or i%10==0: print(i,k,f.get('name'),'ev %.2f grain %d size %d'%(ev,g,s),len(d))
    print(len(keys),'films',total,'bytes')
