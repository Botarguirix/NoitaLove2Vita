# Junta las fotos de la ventana (work/fotos/NOMBRE/v*.png) en work/fotos/NOMBRE.png
import sys,glob
from PIL import Image
n=sys.argv[1]; F=sorted(glob.glob(f'work/fotos/{n}/v*.png')); I=[Image.open(f).convert('RGB') for f in F]
I=[i.crop((8,31,i.width-8,i.height-8)).resize((640,363)) for i in I]
print([(f[-8:-4],i.getextrema()) for f,i in zip(F,I)])
if I:
    o=Image.new('RGB',(1290,370*((len(I)+1)//2)),(40,40,60))
    for k,i in enumerate(I): o.paste(i,(k%2*650,k//2*370))
    o.save(f'work/fotos/{n}.png')
