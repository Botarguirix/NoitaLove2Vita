# Hoja con las imagenes del juego que cumplen un filtro (solo estudio, sale en work). Uso: imagenes.py salida.png "expresion con i,w,h,o" [escala] [ancho]
import sys,struct
from PIL import Image,ImageDraw
d=open('work/imagenes.bin','rb').read(); q=0; D={}; I={}
while q<len(d):
    a=struct.unpack_from('<4i',d,q); q+=16
    if a[0]==-1: D.setdefault(a[2],a[1]); continue
    I[a[0]]=(a[1],a[2],q); q+=a[1]*a[2]*4
e=int(sys.argv[3]) if len(sys.argv)>3 else 2; A=int(sys.argv[4]) if len(sys.argv)>4 else 1500
S=[k for k,(w,h,_) in I.items() if eval(sys.argv[2],{'i':k,'w':w,'h':h,'o':D.get(k,-1)})]; x=y=al=0; P=[]
for k in S:
    w,h,_=I[k]; W=max(w*e,44)
    if x+W>A: x=0; y+=al+14; al=0
    P.append((k,x,y)); x+=W+4; al=max(al,h*e)
o=Image.new('RGB',(A,y+al+14),(70,70,110)); g=ImageDraw.Draw(o)
for k,x,y in P:
    w,h,z=I[k]; m=Image.frombytes('RGBA',(w,h),d[z:z+w*h*4]).resize((w*e,h*e),0); o.paste(m,(x,y+12),m); g.text((x,y),str(k),fill=(255,255,0))
o.save(sys.argv[1]); print(len(S),o.size)
