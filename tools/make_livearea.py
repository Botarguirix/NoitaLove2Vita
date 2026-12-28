# Dibuja iconos y fondo propios (sin nada del juego) en vita/sce_sys
import os
from PIL import Image,ImageDraw,ImageFont
R=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','vita'); S=R+'/sce_sys'; os.makedirs(S+'/livearea/contents',exist_ok=True)
F=lambda n: ImageFont.truetype(R+'/fuentes/letra.ttf',n)
def fondo(w,h):
    i=Image.new('RGB',(w,h),(14,24,60)); d=ImageDraw.Draw(i)
    for k in range(-h,w,max(18,h//7)): d.polygon([(k,h),(k+h,0),(k+h+h//14,0),(k+h//14,h)],fill=(28,64,150) if (k//max(18,h//7))%3 else (230,170,20))
    return i,d
def texto(d,x,y,t,n,c=(255,255,255)): d.text((x,y),t,font=F(n),fill=c,anchor='mm',stroke_width=max(2,n//10),stroke_fill=(8,10,30))
def guarda(i,f): i.quantize(256).save(S+'/'+f)
i,d=fondo(128,128); texto(d,64,44,'NOITU',36); texto(d,64,86,'LOVE 2',32,(255,210,40)); guarda(i,'icon0.png')
i,d=fondo(960,544); texto(d,480,230,'NOITU LOVE 2',110); texto(d,480,330,'Devolution',64,(255,210,40)); guarda(i,'pic0.png')
i,d=fondo(840,500); texto(d,420,150,'NOITU LOVE 2',90); texto(d,420,230,'Devolution - PS Vita',40,(255,210,40)); guarda(i,'livearea/contents/bg.png')
i,d=fondo(280,158); texto(d,140,79,'JUGAR',56); guarda(i,'livearea/contents/startup.png')
open(S+'/livearea/contents/template.xml','w',newline='\n').write('<?xml version="1.0" encoding="utf-8"?>\n<livearea style="a1" format-ver="01.00" content-rev="1">\n  <livearea-background><image>bg.png</image></livearea-background>\n  <gate><startup-image>startup.png</startup-image></gate>\n</livearea>\n')
