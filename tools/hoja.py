# Junta las fotos de una carpeta en una sola hoja: hoja.py carpeta salida.png [columnas]
import sys,glob,os
from PIL import Image,ImageDraw
f=sorted(glob.glob(sys.argv[1]+'/*.bmp')); n=int(sys.argv[3]) if len(sys.argv)>3 else 4
I=[Image.open(x).convert('RGB') for x in f]
if not I: sys.exit('sin fotos')
w,h=I[0].size; H=Image.new('RGB',(n*(w+4),((len(I)+n-1)//n)*(h+16)),(40,40,60)); d=ImageDraw.Draw(H)
for k,i in enumerate(I): x,y=k%n*(w+4),k//n*(h+16); H.paste(i,(x,y+12)); d.text((x+2,y),os.path.basename(f[k])[:-4],fill=(255,255,0))
H.save(sys.argv[2])
