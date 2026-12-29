# Arma los dos adjuntos de un release en build/release/: solo mete la lista cerrada de abajo.  python -I empaqueta.py 0.1.0
import hashlib,os,shutil,sys,zipfile
v=sys.argv[1]; aqui=os.path.dirname(os.path.abspath(__file__)); raiz=os.path.dirname(os.path.dirname(aqui)); sale=os.path.join(raiz,'build','release')
os.makedirs(sale,exist_ok=True)
vpk=os.path.join(sale,f'NoituLove2Vita_v{v}.vpk'); shutil.copyfile(os.path.join(raiz,'build','vita','noitulove2.vpk'),vpk)
permitido=('eboot.bin','sce_sys/','fuentes/')
with zipfile.ZipFile(vpk) as z:
    malos=[n for n in z.namelist() if not n.startswith(permitido) or n.lower().endswith(('.exe','.wgm','.txt')) and not n.startswith('fuentes/')]
    assert not malos,f'el VPK lleva cosas fuera de la lista: {malos}'
zp=os.path.join(sale,f'NoituLove2Vita_herramienta_v{v}.zip')
with zipfile.ZipFile(zp,'w',zipfile.ZIP_DEFLATED) as z:
    for n in ('PREPARAR.bat','preparar.ps1','LEEME.txt'):
        t=open(os.path.join(aqui,n),encoding='utf-8').read().replace('\r\n','\n').replace('\n','\r\n'); z.writestr(n,t.encode('utf-8'))
for f in (vpk,zp): print(hashlib.sha256(open(f,'rb').read()).hexdigest(),os.path.getsize(f),os.path.basename(f))
