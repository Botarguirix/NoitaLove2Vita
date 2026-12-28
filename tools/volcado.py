# Vuelca los eventos del juego a texto legible en work/eventos (solo estudio; nunca a git). Uso: py -3.12 tools/volcado.py
import sys,os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from datos import *
b,L=load(); O=objetos(b,L); X=exts(b,L); F=frames(b,L)
OPS={0:'FIN',2:'+',4:'-',6:'*',8:'/',10:'mod',12:'^',14:'&',16:'|',18:'xor'}
def ob(oi,t):
    if oi&0x8000 : return f'<Q{oi&0x7fff}:{t}>'
    return '<'+O[oi]['nombre']+f'#{oi}>' if oi in O else f'<?{oi}>'
def ex(x):
    s=[]
    for t,n,z in tokens(x):
        if t==0: s.append(OPS.get(n,f'op{n}'))
        elif t==-1 and n==-1: s.append('(')
        elif t==-1 and n==-2: s.append(')')
        elif t==-1 and n==-3: s.append(',')
        elif t==-1 and n==0: s.append(str(struct.unpack_from('<i',z)[0]))
        elif t==-1 and n==23: s.append(repr(struct.unpack_from('<d',z)[0]))
        elif t==-1 and n==3: s.append(repr(st(z)))
        elif t==-1 and n in(24,50): s.append(('$','$S')[n==50]+str(u16(z,4)) if len(z)>=6 else f'G{n}:{z.hex()}')
        elif t>=2: s.append(f'{t}.{n}'+ob(u16(z,0),t)+(z[4:].hex() if len(z)>4 else ''))
        else: s.append(f'{t}.{n}'+(('{'+z.hex()+'}') if z else ''))
    return ' '.join(s)
def par(pc,d):
    if pc in EXPR: return ('' if pc in(22,45,15,27,28,53,54) and u16(d,0)==0 else f'cmp{u16(d,0)} ')+ex(d[2:])
    if pc==1: return 'O'+ob(u16(d,2),s16(d,4))
    if pc in(9,16):
        f='<6hI2h2h'; v=struct.unpack_from('<8h',d); s=f'P(par {v[0] if v[0]==-1 else ob(u16(d,0),s16(d,16))} fl {v[1]&0xffff:x} x{v[2]} y{v[3]} pend{v[4]} ang{v[5]} dir {u32(d,12):x} resto {d[16:].hex()})'
        return s+(' CREA'+ob(u16(d,24),0) if pc==9 else '')
    if pc in(6,35): return 'S'+repr(d[4:].split(b'\0')[0].decode('latin1'))
    if pc in(2,13): return 'T%d'%struct.unpack_from('<i',d)
    return f'p{pc}:{d[:40].hex()}'
if __name__=='__main__':
    use=C(); ejp={}
    for i,(nm,c,H,E) in enumerate(F):
        with open(f'work/eventos/{i:02d}_{nm.replace(" ","_")}.txt','w',encoding='utf8') as f:
            f.write(f'cual {H["cual"]}\n'); niv=0
            for k,g in enumerate(E):
                t0,n0=g['c'][0][:2]
                if (t0,n0)==(-1,-11): niv-=1
                f.write(f'{"  "*max(niv,0)}[{k}] fl {g["fl"]:x} {g["raw"]}\n')
                for q in 'ca':
                    for t,n,oi,oil,f1,f2,P in g[q]:
                        z=(q,t,n); use[z]+=1; s=' ; '.join(par(*p) for p in P); ejp.setdefault(z,[]).append(s) if len(ejp.get(z,[]))<3 else None
                        f.write(f'{"  "*max(niv,0)}   {"si" if q=="c" else "->"} {"NO " if q=="c" and f2&1 else ""}{t}:{n} {ob(oi,t) if t>=2 else ""} [{f1:x},{f2:x}] {s}\n')
                if (t0,n0)==(-1,-10): niv+=1
    import json
    with open('work/eventos/uso.txt','w',encoding='utf8') as f:
        for z,n in sorted(use.items()): f.write(f'{z[0]} {z[1]}:{z[2]} x{n}  '+' || '.join(e[:170] for e in ejp[z][:2])+'\n')
