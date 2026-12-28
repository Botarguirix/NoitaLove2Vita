import struct,zlib,sys,collections
sys.path.insert(0,'.')
u16=lambda b,o:struct.unpack_from('<H',b,o)[0]; s16=lambda b,o:struct.unpack_from('<h',b,o)[0]; u32=lambda b,o:struct.unpack_from('<I',b,o)[0]
G=r'C:\Program Files (x86)\Steam\steamapps\common\Noitu Love 2 Devolution\\'
def lista(b,q,end):
    L=[]
    while q+8<=end:
        t,f,l=struct.unpack_from('<HHI',b,q); L.append((t,f,q+8,l)); q+=8+l
        if t==0x7f7f: break
    return L
def leer(b,c):
    t,f,o,l=c; d=b[o:o+l]
    if f==0: return d
    if f==1: return zlib.decompress(d[8:8+u32(d,4)])
    return None
def st(d,o=0):
    return d[o:d.index(b'\0',o)].decode('latin1') if d else ''
import collections,pickle
C=collections.Counter
def load(f='nl2.exe'):
    b=open(G+f,'rb').read(); i=b.index(b'PAME\x02\x03'); L=lista(b,i+16,len(b)); return b,L
def grupo(d,q):
    z,nc,na,fl=struct.unpack_from('<hBBH',d,q); fin=q-z; g={'fl':fl,'raw':d[q+6:q+14].hex(),'c':[],'a':[]}; q+=14
    for i in range(nc+na):
        sz,t,n,oi,oil,f1,f2,np,dt=struct.unpack_from('<HhhHhBBBB',d,q); p=q+14+(2 if i<nc else 0); P=[]
        for _ in range(np):
            ps,pc=struct.unpack_from('<Hh',d,p); P.append((pc,d[p+4:p+ps])); p+=ps
        g['c' if i<nc else 'a'].append((t,n,oi,oil,f1,f2,P)); q+=sz
    assert q==fin; return g
def eventos(d):
    q=0; R=[]; H={}
    while q<len(d):
        tag=d[q:q+4]; q+=4
        if tag==b'ER>>':
            H['cab']=struct.unpack_from('<3H',d,q); q+=6+34; nq=u16(d,q); q+=2; H['cual']=[struct.unpack_from('<Hh',d,q+4*i) for i in range(nq)]; q+=4*nq
        elif tag==b'ERes': q+=4
        elif tag==b'ERev':
            e=q+4+u32(d,q); q+=4
            while q<e: z=abs(s16(d,q)); R.append(grupo(d,q)); q+=z
        elif tag==b'<<ER': break
        else: raise ValueError((tag,q))
    return H,R
def tokens(x):
    q=0;R=[]
    while q+4<=len(x):
        t,n=struct.unpack_from('<hh',x,q)
        if t==0 and n==0: break
        sz=u16(x,q+4); R.append((t,n,x[q+6:q+sz])); q+=max(sz,6)
    return R
EXPR={22,23,45,46,15,27,59,62,28,53,54}
def objetos(b,L):
    t,f,o,l=next(x for x in L if x[0]==0x2229); n=u32(b,o); q=o+4; R={}
    for _ in range(n):
        S=lista(b,q,o+l); q=S[-1][2]+S[-1][3]; D={x[0]:leer(b,x) for x in S}; h=D[0x4444]
        R[u16(h,0)]=dict(tipo=s16(h,2),flags=u16(h,4),ink=u32(h,8),inkp=u32(h,12),nombre=st(D.get(0x4445,b'\0')),prop=D.get(0x4446,b''))
    return R
def exts(b,L):
    d=leer(b,next(x for x in L if x[0]==0x2234)); n=u16(d,0); q=4; R={}
    for _ in range(n): z=abs(s16(d,q)); R[u16(d,q+2)]=st(d,q+16); q+=z
    return R
def frames(b,L):
    R=[]
    for t,f,o,l in L:
        if t==0x3333:
            c={x[0]:x for x in lista(b,o,o+l)}; H,E=eventos(leer(b,c[0x333d])); R.append((st(leer(b,c[0x3335])),c,H,E))
    return R
