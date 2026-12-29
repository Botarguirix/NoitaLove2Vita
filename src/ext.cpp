// Las 11 extensiones que usa el juego, hechas a mano a partir de lo que hacen las originales.
#include "motor.h"
#include "plat.h"
#include <algorithm>
// ---- archivos: las partidas van a su carpeta; nunca se escribe en los originales
static std::string relativa(const U16& s){ std::string r=utf8(s); size_t k=r.find_last_of("/\\:"); if(k!=std::string::npos) r=r.substr(k+1); return r.empty()?"raro.dat":r; }
std::string rutaEscribe(const U16& s){ return plat::partida(relativa(s).c_str()); }
std::string rutaLee(const U16& s){ return plat::partida(relativa(s).c_str()); }
static bool leeTodo(const std::string& f,Bytes& b){ b.clear(); FILE* a=fopen(f.c_str(),"rb"); if(!a) return false; fseek(a,0,SEEK_END); long n=ftell(a); fseek(a,0,SEEK_SET); b.resize(n>0?n:0); size_t l=b.empty()?0:fread(b.data(),1,b.size(),a); fclose(a); return l==b.size(); }
static bool escribeTodo(const std::string& f,const Bytes& b){ std::string t=f+".tmp"; FILE* a=fopen(t.c_str(),"wb"); if(!a){ plat::registro("[error] no puedo escribir %s\n",f.c_str()); return false; } bool ok=fwrite(b.data(),1,b.size(),a)==b.size(); if(fclose(a)) ok=false; if(ok){ remove(f.c_str()); ok=rename(t.c_str(),f.c_str())==0; } if(!ok) plat::registro("[error] fallo al guardar %s\n",f.c_str()); return ok; }
// ---- creacion. d: datos propios de la extension
static const uint8_t* datosDe(const Obj* o,size_t& n){ const Bytes& p=o->inf->prop; size_t q=o->inf->pExt?(size_t)o->inf->pExt+20:0; n=q&&q<p.size()?p.size()-q:0; return n?&p[q]:nullptr; }
static U16 textoDe(const uint8_t* p,size_t n){ size_t k=0; while(k<n&&p[k]) k++; return cad(p,k+(k<n)); }
void extCrea(Obj* o){ size_t n; const uint8_t* d=datosDe(o,n); if(!d) return; switch(o->tipo){
    case 34: { auto* e=new ExtMatriz; o->ext=e; e->base1=false; if(n>=16) e->base1=rU32(d+12)&4; break; }
    case 35: { auto* e=new ExtLetras; o->ext=e; if(n<0x1bf4) break; auto G=[&](int k){ return rS32(d+k); }; o->w=o->tw=rU16(d+4); o->h=o->th=rU16(d+6); e->txt=textoDe(d+0x8c,0x500); e->cw=std::max(1,G(0x590)); e->ch=std::max(1,G(0x594)); e->ex=G(0x598); e->ey=G(0x59c); e->iw=std::max(e->cw,G(0x5a4)); e->ox=G(0x5ac); e->oy=G(0x5b0); e->fl=G(0x5b4); e->tab=G(0x5b8); e->img=rU16(d+0x5bc); for(int i=0;i<4;i++) e->mar[i]=G(0x1bc0+4*i); e->ali=G(0x1bd0); e->alv=G(0x1bd4);
        for(auto& q:e->pos) q=-1; int col=e->iw/e->cw; for(int i=0;i<256&&0x5be +i<(int)n&&d[0x5be +i];i++) e->pos[d[0x5be +i]]=(int16_t)i; e->col=col; break; }
    case 36: o->ext=new Ext; break;
    case 39: case 41: { auto* e=new ExtCaja; o->ext=e; if(n>=22){ o->w=rU16(d); o->h=rU16(d+2); uint32_t f=rU32(d+4); e->modo=f&0x10000?0:f&0x20000?1:2; e->img=rU16(d+20); } break; } }
    if(o->ext) o->ext->tipo=o->tipo; }
double selValor(Obj* o,int i){ return (unsigned)i<NVAL?aDob(o->val[i]):0; }
int teclaDe(const std::string&){ return 0; }
// ---- claves guardadas (AssArray). Hay una sola tabla para todo el juego
static std::unordered_map<std::string,int32_t> claves; static std::string llave(const Num& n){ std::string s; for(char16_t c:aTxt(n)) s+=(char)c; return s; }
static void guardaClaves(const std::string& f){ std::vector<std::pair<std::string,int>> v(claves.begin(),claves.end()); std::sort(v.begin(),v.end()); Bytes b; for(auto& k:v){ std::string l=k.first+"="+std::to_string(k.second)+"\n"; b.insert(b.end(),l.begin(),l.end()); } escribeTodo(f,b); }
static bool cargaClaves(const std::string& f){ Bytes b; if(!leeTodo(f,b)) return false; claves.clear(); std::string t(b.begin(),b.end()); for(size_t i=0;i<t.size();){ size_t k=t.find('\n',i); if(k==std::string::npos) k=t.size(); size_t q=t.rfind('=',k); if(q!=std::string::npos&&q>=i&&q<k) claves[t.substr(i,q-i)]=atoi(t.c_str()+q+1); i=k+1; } return true; }
// ---- letras (Text Blitter): se colocan al final de cada paso, avisando a las reglas en cada renglon y en cada letra como el original
void extLetras(){ for(auto* l:M.listas) if(l->tipo==35) for(Obj *o=l->prim,*s;o;o=s){ s=o->sig; if(!o->ext||o->destr) continue; auto* e=(ExtLetras*)o->ext; e->dib.clear(); if(!M.visible(o)) continue;
        struct R { size_t a; int n; }; std::vector<R> L; const U16 t=e->txt; { size_t a=0; for(size_t i=0;;i++){ if(i>=t.size()){ L.push_back({a,(int)(i-a)}); break; } if((e->fl&0x40)&&(t[i]=='\r'||(t[i]=='\\'&&(e->fl&2)&&i+1<t.size()&&t[i+1]=='n'))){ L.push_back({a,(int)(i-a)}); if(t[i]=='\\'||(i+1<t.size()&&t[i+1]=='\n')) i++; a=i+1; } } }
        const int px=e->cw+e->ex,py=e->ch+e->ey,W=o->w-e->mar[0]-e->mar[2],H=o->h-e->mar[1]-e->mar[3]; const bool av=e->fl&0x800; e->nl=(int)L.size(); if(av&&(e->fl&0x1000)) evDispara(l->letras[0],o,0,nullptr);
        int y=o->arr()-M.sy+e->mar[1]; if(e->alv==1) y+=H/2-e->nl*py/2; else if(e->alv==2) y+=H-e->nl*py;
        for(auto& r:L){ int x=o->izq()-M.sx+e->mar[0]; if(e->ali==1) x+=(W-px*r.n)/2; else if(e->ali==2) x+=W-px*r.n; if(av&&(e->fl&0x4000)) evDispara(l->letras[2],o,0,nullptr); int bx=x;
            for(int i=0;i<r.n;i++){ uint8_t c=(uint8_t)t[r.a+i]; int k=e->pos[c]; k=k<0?0:k; e->x=av?bx:x; e->y=y; e->sx=k%e->col*e->cw; e->sy=k/e->col*e->ch; e->w=e->cw; e->h=e->ch; e->c=c; if(av&&(e->fl&0x10000)) evDispara(l->letras[4],o,0,nullptr); if(e->c!=c){ k=std::max<int>(0,e->pos[e->c]); e->sx=k%e->col*e->cw; e->sy=k/e->col*e->ch; } if(c!=' ') e->dib.push_back({(int16_t)(e->x+M.sx-o->x),(int16_t)(e->y+M.sy-o->y),(int16_t)(e->sx+e->ox),(int16_t)(e->sy+e->oy),(int16_t)e->w,(int16_t)e->h,(uint8_t)e->c}); x+=av?e->w:px; bx+=px; }
            y+=py; if(av&&(e->fl&0x8000)) evDispara(l->letras[3],o,0,nullptr); }
        if(av&&(e->fl&0x2000)) evDispara(l->letras[1],o,0,nullptr); } }
bool extCond(int t,int n,Obj* o,const Ex* const* p,int np,int ol2){ switch(t*1000-n){
    case 36081: return claves.count(llave(evExp(p[0])))>0; case 38082: return modSuena(); }
    static int a=0; if(a++<20) plat::registro("[ext] condicion sin hacer %d:%d\n",t,n); return false; }
void extAcc(int t,int n,Obj* o,const Ex* const* p,int np){ auto T=[&](int i){ return aTxt(evExp(p[i])); }; auto E=[&](int i){ return i<np&&p[i]?evEnt(p[i]):0; }; switch(t){
    case 32: case 33: return;                      // ventana y pantalla completa: aqui no hay ventana
    case 34: if(n==93){ auto* e=(ExtMatriz*)o->ext; int v=E(0),i=E(1)-(e->base1?1:0); if(i>=0&&i<65536){ if(i>=(int)e->v.size()) e->v.resize(i+1,0); e->v[i]=v; } return; } break;
    case 35: { auto* e=(ExtLetras*)o->ext; switch(n){ case 80: e->txt=T(0); return; case 140: e->x=E(0); return; case 143: e->sy=E(0); return; case 144: e->w=E(0); return; } break; }
    case 36: switch(n){ case 80: { std::string k=llave(evExp(p[0])); int v=E(1); if(!k.empty()) claves[k]=v; return; } case 82: claves.erase(llave(evExp(p[0]))); return; case 88: guardaClaves(rutaEscribe(T(0))); return; case 89: if(!cargaClaves(rutaLee(T(0)))) plat::registro("[partida] aun no hay %s\n",relativa(T(0)).c_str()); return; case 106: case 107: return; } break;
    case 38: switch(n){ case 83: case 85: return; case 101: if(!E(0)) modRepite(true); return; case 102: if(!E(0)) modRepite(false); return; case 87: modCarga(E(0),E(1)); return; case 82: if(!E(1)) modPista(E(0)); return;
        // El juego usa solo la pista 0; alguna orden lleva otra por descuido (30, 70) y el original no hacia nada
        case 91: if(!E(0)) modToca(); return; case 92: if(!E(0)) modPara(); return; case 93: if(!E(0)) modFunde(E(1)); return; case 95: if(!E(0)) modVol(E(1)); return; } break;
    case 39: case 41: if(n==81){ int x=E(0),y=E(1); M.pon(o,x,y); return; } break;
    case 40: if(n==95){ sensRaton=E(0); return; } break;
    case 42: { int v=E(0); if(n==80) M.ent.ratX=std::max(0,std::min(M.ventW-1,v)); else if(n==81) M.ent.ratY=std::max(0,std::min(M.ventH-1,v)); else break; return; } }
    static int a=0; if(a++<20) plat::registro("[ext] accion sin hacer %d:%d\n",t,n); }
int sensRaton=10;
int extAridad(int t,int n){ switch(t){ case 34: return n==85?1:0; case 36: return n==80?1:0; case 37: return n==136||n==138?4:0; case 38: return n==82?1:0; } return 0; }
Num extExp(int t,int n,Obj* o,const Num* a){ switch(t){
    case 32: return Num(n==84?960:544);
    case 34: { if(!o) return Num(0); auto* e=(ExtMatriz*)o->ext; int i=aEnt(a[0])-(e->base1?1:0); return Num(i>=0&&i<(int)e->v.size()?e->v[i]:0); }
    case 35: { if(!o) return n==80?Num(&vacio):Num(0); auto* e=(ExtLetras*)o->ext; switch(n){ case 80: return Num(&e->txt); case 97: return Num(e->ex); case 112: case 126: return Num(e->nl); case 130: return Num(e->sy); case 131: return Num(e->w); case 134: return Num((int)e->c); } break; }
    case 36: { auto i=claves.find(llave(a[0])); return Num(i==claves.end()?0:i->second); }
    case 37: { float x1=(float)aDob(a[0]),y1=(float)aDob(a[1]),x2=(float)aDob(a[2]),y2=(float)aDob(a[3]); if(n==136) return Num((double)sqrtf((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2))); float g=(float)atan2(y1-y2,x2-x1); if(g<0) g+=6.2831853f; return Num((double)(g*57.29578f)); }
    case 38: return Num(modVolDe());
    case 39: case 41: return Num(o?(n==114?o->x:o->y):0);
    case 40: return Num(sensRaton); case 42: return Num(n==80?M.ent.ratX:M.ent.ratY); }
    static int k=0; if(k++<20) plat::registro("[ext] expresion sin hacer %d:%d\n",t,n); return Num(0); }
