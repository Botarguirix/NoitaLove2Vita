// Arranque y bucle: 60 pasos por segundo. Admite pruebas sin mirar la pantalla (--pasos, --fotos, --guion, --raton).
#include "motor.h"
#include "plat.h"
#include "img.h"
#include "mods.h"
#include <algorithm>
#include <cstdlib>
#include <map>
#include <list>
#ifdef _WIN32
static int setenv(const char* k,const char* v,int){ return _putenv_s(k,v); }
#endif
#ifdef __vita__
#define CARPETA_DATOS "ux0:data/noitulove2"
#endif
struct Orden { uint32_t ini,fin,b; }; static std::vector<Orden> guion; static std::vector<uint32_t> fotos; struct Toque { uint32_t ini,fin; int x,y,b; }; static std::vector<Toque> toques;
static uint32_t boton(const std::string& s){ static const struct{ const char* n; uint32_t b; } T[]={{"arr",plat::ARR},{"aba",plat::ABA},{"izq",plat::IZQ},{"der",plat::DER},{"x",plat::CRUZ},{"o",plat::CIRC},{"c",plat::CUAD},{"t",plat::TRI},{"l",plat::BOT_L},{"r",plat::BOT_R},{"start",plat::START},{"select",plat::SELECT}}; for(auto& t:T) if(s==t.n) return t.b; return 0; }
void controles(const plat::Mando& m,uint32_t b,bool prueba,int px,int py,int pb); void controlesLista(); void piloto(const plat::Mando& m,uint32_t t); void pilotoNivel(const plat::Mando& m,uint32_t t); extern bool pilInmortal; extern int pilEmpuja;
// --mando t:que:a:b[:dura], para probar sin consola: toque (x,y del panel delantero en 960x544), stick (derecho, de -100 a 100), giro (milesimas de grado por paso), atras (a = 1 arriba, 2 abajo, 3 izquierda, 4 derecha)
struct Gesto { uint32_t ini,fin; char q; float a,b; }; static std::vector<Gesto> gestos; static int mGiro=-1,mAyuda=1;
static void entrada(plat::Mando m,uint32_t b,uint32_t t){ static float ux=480,uy=272; if(!gestos.empty()){ m.mx=ux; m.my=uy; m.mb=0; } for(auto& g:gestos) if(t>=g.ini&&t<g.fin){ if(g.q=='t'){ m.mx=ux=g.a; m.my=uy=g.b; m.mb=1; } else if(g.q=='s'){ m.rx=g.a/100; m.ry=g.b/100; } else if(g.q=='g'){ m.gx=g.b/1000; m.gy=g.a/1000; } else if(g.q=='a'&&t==g.ini){ static const int D[5]={0,plat::ARR,plat::ABA,plat::IZQ,plat::DER}; m.gesto=D[(int)g.a%5]; } } for(auto& q:toques) if(t>=q.ini&&t<q.fin){ controles(m,b,true,q.x,q.y,q.b); return; } controles(m,b,false,0,0,0); }
int main(int n,char** a){ std::vector<std::string> ar; for(int i=1;i<n;i++) ar.push_back(a[i]); uint32_t pasos=0,lista=0; std::vector<std::pair<int,int>> globs; int esc0=0; bool mudo=false,pilN=false,rapido=false,resumen=false,diag=false,pil=false;
#ifdef __vita__
    std::string datos=CARPETA_DATOS "/data/",salida=CARPETA_DATOS; ar.clear(); FILE* marca=fopen("app0:pruebas.txt","rb"); if(marca) fclose(marca); if(FILE* f=marca?fopen(CARPETA_DATOS "/prueba.txt","rb"):nullptr){ char b[2000]={}; size_t k=fread(b,1,1999,f); fclose(f); std::string t; for(size_t i=0;i<=k;i++){ if(i==k||b[i]<=' '){ if(!t.empty()) ar.push_back(t); t.clear(); } else t+=b[i]; } }   // pruebas a distancia: solo el VPK de pruebas lleva esa marca
#else
    std::string datos="C:/Program Files (x86)/Steam/steamapps/common/Noitu Love 2 Devolution/",salida="work/fotos"; if(const char* g=getenv("NL2_DATOS")) datos=g;
#endif
    auto trozos=[](const std::string& f,auto g){ for(size_t p=0;p<f.size();){ size_t q=f.find(',',p); if(q==std::string::npos) q=f.size(); g(f.substr(p,q-p)); p=q+1; } };
    for(size_t i=0;i<ar.size();i++){ const std::string s=ar[i]; auto V=[&]{ return i+1<ar.size()?ar[++i]:std::string(); }; if(s=="--datos") datos=V(); else if(s=="--pasos") pasos=atoi(V().c_str()); else if(s=="--escena") esc0=atoi(V().c_str()); else if(s=="--rapido") rapido=true; else if(s=="--mudo") mudo=true; else if(s=="--resumen") resumen=true; else if(s=="--diag") diag=true; else if(s=="--piloto") pil=true; else if(s=="--glob") trozos(V(),[&](std::string o){ int k=0,v=0; if(sscanf(o.c_str(),"%d=%d",&k,&v)==2) globs.push_back({k,v}); }); else if(s=="--nivel") pilN=true; else if(s=="--inmortal") pilInmortal=true; else if(s=="--empuja") pilEmpuja=atoi(V().c_str()); else if(s=="--salida") salida=V(); else if(s=="--lista") lista=atoi(V().c_str()); else if(s=="--perfil") evPerfilInicia();
        else if(s=="--fotos") trozos(V(),[&](std::string o){ unsigned d=0,h=0,c=1; int k=sscanf(o.c_str(),"%u-%u/%u",&d,&h,&c); if(k<2) h=d; for(;d<=h&&c;d+=c) fotos.push_back(d); });   // 100 o 0-600/60
        else if(s=="--mando") trozos(V(),[&](std::string o){ unsigned t=0,d=4; char q[16]=""; float x=0,y=0; if(sscanf(o.c_str(),"%u:%15[a-z]:%f:%f:%u",&t,q,&x,&y,&d)>=4) gestos.push_back({t,t+d,q[0],x,y}); });
        else if(s=="--entorno"){ std::string v=V(); size_t i=v.find('='); if(i!=v.npos){ static std::list<std::string> L; L.push_back(v.substr(0,i)); const char* k=L.back().c_str(); setenv(k,v.c_str()+i+1,1); } }   // NL2_...=valor, para la Vita
        else if(s=="--mods"){ int g=0,ay=1; sscanf(V().c_str(),"%d,%d",&g,&ay); mGiro=g; mAyuda=ay; }   // giro 0-3, ayuda 0-1
        else if(s=="--raton") trozos(V(),[&](std::string o){ unsigned t=0,d=4; int x=0,y=0,b=0; if(sscanf(o.c_str(),"%u:%d:%d:%d:%u",&t,&x,&y,&b,&d)>=3) toques.push_back({t,t+d,x,y,b}); });   // tic:x:y[:botones[:dura]]
        else if(s=="--guion") trozos(V(),[&](std::string o){ unsigned t=0,d=4,cada=0,veces=1; char n[16]=""; if(sscanf(o.c_str(),"%u:%15[a-z]:%u:%u:%u",&t,n,&d,&cada,&veces)<2) return; for(unsigned i=0;i<veces;i++) guion.push_back({t+i*cada,t+i*cada+d,boton(n)}); }); }   // tic:boton[:dura[:cada:veces]]
    if(!plat::iniciar("Noitu Love 2: Devolution")) return 1; if(rapido) plat::sinEspera(); plat::registro("[inicio] Noitu Love 2 Vita, datos en %s\n",datos.c_str()); double t0=plat::segundos(); if(!M.abrir(datos)){ plat::registro("[error] falta nl2.exe en %s\n",datos.c_str()); plat::cerrar(); return 1; } plat::registro("[inicio] datos leidos en %.2f s: %d imagenes, %d escenas, %d sonidos\n",plat::segundos()-t0,M.ccn.nImagenes(),M.ccn.nCuadros,M.ccn.nSonidos());
#ifndef __vita__
    if(const char* d=getenv("NL2_IMAGENES")){   // vuelca las imagenes a un archivo suelto para mirarlas (tools/imagenes.py)
        if(FILE* f=fopen(d,"wb")){ for(auto* o:M.ccn.oi) if(o) for(auto* q:o->anim) if(q) for(auto& r:q->dir) if(!r.img.empty()){ int32_t z[4]={-1,o->handle,(int)r.img[0],(int)r.img.size()}; fwrite(z,4,4,f); }
            for(int i=0;i<M.ccn.nImagenes();i++){ Imagen q; if(!M.ccn.medida(i).w||!M.ccn.imagen(i,q)) continue; int32_t z[4]={i,q.w,q.h,0}; fwrite(z,4,4,f); fwrite(q.px.data(),1,q.px.size(),f); } fclose(f); } for(auto* o:M.ccn.oi) if(o&&o->tipo==3&&o->prop.size()>38){ size_t q=o->pSis; if(!q||q+20>o->prop.size()) continue; const uint8_t* b=&o->prop[0]; int n=rS32(b+q+12); for(int i=0;i<n;i++){ size_t z=q+rS32(b+q+16+4*i)+8; U16 t=cad(b+z,o->prop.size()-z); vitaTexto(t); plat::registro("[texto] %d.%d %s\n",o->handle,i,utf8(t).c_str()); } }
        plat::cerrar(); return 0; }
#endif
    if(resumen){ int im=0,mal=0,so=0,sm=0,es=0; for(int i=0;i<M.ccn.nImagenes();i++) if(M.ccn.medida(i).w){ Imagen q; if(M.ccn.imagen(i,q)&&q.px.size()==(size_t)q.w*q.h*4) im++; else mal++; } for(int i=0;i<M.ccn.nSonidos();i++) if(M.ccn.haySonido(i)){ Sonido q; if(M.ccn.sonido(i,q)&&!q.pcm.empty()) so++; else sm++; } for(int i=0;i<M.ccn.nCuadros;i++){ Cuadro c; if(M.ccn.cuadro(i,c)) es++; } plat::registro("[resumen] escenas %d, imagenes %d (mal %d), sonidos %d (mal %d)\n",es,im,mal,so,sm); plat::cerrar(); return 0; }
    dibInicia(); modsInicia(); if(mGiro>=0){ mods.giro=mGiro; mods.ayuda=mAyuda; } modAbre(M.dirDatos+"nl2.wgm"); if(const char* c=getenv("NL2_MUSICA")){ modPrueba(c,60); plat::cerrar(); return 0; } if(!rapido) sonInicia(); else if(mudo) sonMudo(); if(!salida.empty()&&!fotos.empty()) plat::carpeta(salida); if(!M.entra(esc0)) return 1; for(auto& g:globs) if(g.first<(int)M.glob.size()) M.glob[g.first]=Num(g.second);
    // La logica va siempre a 60 pasos por segundo; si un cuadro llega tarde se dan los pasos que falten sin dibujarlos
    plat::Mando m; double lg=0,db=0,pr=0,pl=0,pd=0,reloj=plat::segundos(),tv=reloj; int c=0,cd=0,sinDib=0; double fps=60,msm=0; uint32_t sel=0; int largos=0;
    for(uint32_t t=0;!pasos||t<pasos;t++){ if(!plat::cuadro(m)) break; uint32_t ex=0; for(auto& g:guion) if(t>=g.ini&&t<g.fin) ex|=g.b; uint32_t tot=m.b|ex|(m.lx<-.5f?plat::IZQ:0)|(m.lx>.5f?plat::DER:0)|(m.ly<-.6f?plat::ARR:0)|(m.ly>.5f?plat::ABA:0),pu=tot&~sel; sel=tot; double a0=plat::segundos();
        if(!modsPaso(pu)){ plat::conGiro=mods.giro>0; if(pil) piloto(m,t); else if(pilN) pilotoNivel(m,t); else entrada(m,modsTraga(tot)?0:tot,t); if(!M.paso()) break; } double a1=plat::segundos(); lg+=a1-a0; pl=std::max(pl,a1-a0); c++;
        if(mudo&&rapido) sonMudoPaso(); reloj+=1/60.; bool foto=std::find(fotos.begin(),fotos.end(),t)!=fotos.end(); if(!rapido&&!foto&&a1-reloj>1/60.&&sinDib<2&&!modsAbierto()){ sinDib++; continue; } if(a1-reloj>.1) reloj=a1; sinDib=0;
        double a2=plat::segundos(); dondeVa=4; dibCuadro(); dibRemata(fps,msm); dondeVa=0; double a3=plat::segundos(); plat::presentar(); double a4=plat::segundos(); db+=a3-a2; pr+=a4-a3; pd=std::max(pd,a3-a2); cd++; if(a4-tv>.025) largos++;
        fps+=(1/std::max(1e-3,a4-tv)-fps)*.05; msm+=((a1-a0+a3-a2)*1000-msm)*.05; imgFondo(msm<9); tv=a4; if(!rapido&&reloj>a4+1/60.) plat::duerme((int)((reloj-a4-1/60.)*1000));
        if(foto&&getenv("NL2_OPCIONES")){ controlesLista(); plat::registro("[mira] %u en %d,%d\n",(unsigned)t,M.ent.ratX,M.ent.ratY); } if(foto){ if(diag) dibDiag(); char b[300]; snprintf(b,300,"%s/%06u.bmp",salida.c_str(),(unsigned)t); dibFoto(b); }
#ifndef __vita__
        if(const char* q=getenv("NL2_GLOB")){ static std::map<int,double> an; for(const char* p=q;p;p=strchr(p,','),p=p?p+1:p){ int i=atoi(p); double v=i>=0&&i<(int)M.glob.size()?aDob(M.glob[i]):0; if(!an.count(i)||an[i]!=v){ an[i]=v; plat::registro("[glob] %u $%d = %g\n",(unsigned)t,i,v); } } }
        if(const char* q=getenv("NL2_MIRA")) if(t%(getenv("NL2_CADA")?atoi(getenv("NL2_CADA")):20)==0){ int oi=atoi(q); for(auto* l:M.listas) if(l->oi==oi) for(Obj* o=l->prim;o;o=o->sig){ std::string s; for(int i=0;i<26;i++){ char z[40]; snprintf(z,40,"%g ",aDob(o->val[i])); s+=z; } plat::registro("[mira] %u #%d (%d,%d) fl %x an %d img %d dir %d vel %d cap %d vis %d cnt %g: %s\n",(unsigned)t,o->num,o->x,o->y,o->fl,o->an,o->img,o->dir,o->mVel,o->capa,o->vis,aDob(o->cnt),s.c_str()); } }
#endif
        if(lista&&t==lista) for(size_t k=0;k<M.capas.size();k++){ plat::registro("[capa] %d filtro %x fl %x coef %g %g vis %d scroll %d,%d\n",(int)k,M.capas[k].filtro,M.capas[k].flags,M.capas[k].cx,M.capas[k].cy,M.capas[k].vis,M.sx,M.sy); auto di=[&](Obj* o,const char* q){ plat::registro("[%s] %s oi %d t%d (%d,%d) %dx%d an %d dir %d img %d vis %d tinta %d filtro %x cnt %g txt '%s'\n",q,o->inf->nombre.c_str(),o->oi,o->tipo,o->x-M.sx,o->y-M.sy,o->w,o->h,o->an,o->dir,o->img,o->vis,o->tinta,o->filtro,aDob(o->cnt),utf8(o->txt).c_str()); }; for(Obj* o:M.alFondo[k]) di(o,"fondo"); for(Obj* o=M.capas[k].atras;o;o=o->zDel) di(o,"obj"); }
        if(c>=600||t+1==pasos){ double L=lg*1000/c,D=db*1000/std::max(1,cd),P=pr*1000/std::max(1,cd); const char* que=cd*100>=c*97?"a 60":L*c/cd+D>15?(L*c/cd>D?"[CPU-bound] eventos del juego":"[CPU-bound] preparar el dibujo"):P>4?"[GPU-bound] espera a la grafica":"[bandwidth-bound] lecturas o subidas a mitad de juego"; plat::registro("[ritmo] paso %u escena %d, %d objetos, %d de %d pasos dibujados (%d largos), %s: logica %.2f ms (max %.1f), dibujo %.2f ms (max %.1f), espera %.2f ms | %s | %s\n",(unsigned)t,M.nCuadro,M.nObj,cd,c,largos,que,L,pl*1000,D,pd*1000,P,dibEstado().c_str(),sonEstado().c_str()); evPerfilSaca(); std::string me=plat::memoria(); if(!me.empty()) plat::registro("[memoria] %s\n",me.c_str()); lg=db=pr=pl=pd=0; c=cd=largos=0; }
    } sonParaTodo(); imgGuarda(); plat::registro("[fin] tic %u\n",(unsigned)M.tic); plat::cerrar(); return 0; }
