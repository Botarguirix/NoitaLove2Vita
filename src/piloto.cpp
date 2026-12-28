// --nivel: jugador automatico para las pruebas. Avanza, salta si se atasca, apunta al enemigo mas cercano y golpea, siempre con botones de la Vita.
// --inmortal: la vida no baja, para poder recorrer niveles enteros.
#include "motor.h"
#include "plat.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <set>
#include <unordered_map>
using namespace plat;
bool pilInmortal=false; int pilEmpuja=0;   // --empuja N: tras N pasos sin avanzar lo adelanta, y lo anota
void controles(const Mando& m,uint32_t b,bool prueba,int px,int py,int pb);
bool enemigo(const Obj* o){ static std::unordered_map<int,bool> E; auto i=E.find(o->oi); if(i!=E.end()) return i->second; const std::string& n=o->inf->nombre; bool v=o->tipo==2&&(n.rfind("ENEMY",0)==0||(n.rfind("Boss",0)==0&&n.find("Meter")==n.npos&&n.find("Name")==n.npos&&n.find("health")==n.npos)); return E[o->oi]=v; }
template<class F> static void cada(int oi,F f){ for(Obj* o:M.hueco) if(o&&o->oi==oi&&!o->destr&&!o->muere) f(o); }
// Camino por los huecos del escenario (casillas de 16 puntos) hasta el sitio mas lejano de la salida del nivel: dice hacia donde hay que ir en las torres
static int inX=0,inY=0;
static std::vector<std::pair<int,int>> vuelo;   // sitios por los que se le lleva, de 8 en 8 puntos, hasta pisar suelo
static bool camino(Obj* j){ const double t0=plat::segundos(); vuelo.clear(); const int W=M.cu.w/16,H=M.cu.h/16,x0=j->x,y0=j->y; std::vector<int8_t> lib(W*H,-1);
    auto libre=[&](int c){ int8_t& l=lib[c]; if(l<0){ M.pon(j,(c%W)*16+8,(c/W)*16+8); l=!M.chocaFondo(j,false); } return l==1; };
    auto anchura=[&](int c0,std::vector<int>& D){ D.assign(W*H,-1); std::vector<int> Q{c0}; D[c0]=0; for(size_t k=0;k<Q.size();k++){ const int c=Q[k],x=c%W,y=c/W; for(int i=0;i<4;i++){ const int a=x+(i==0)-(i==1),b=y+(i==2)-(i==3); if(a<1||b<1||a>=W-1||b>=H-1) continue; const int n=b*W+a; if(D[n]<0&&libre(n)){ D[n]=D[c]+1; Q.push_back(n); } } } };
    auto casilla=[&](int x,int y){ return std::max(1,std::min(H-2,y/16))*W+std::max(1,std::min(W-2,x/16)); };
    std::vector<int> A,B; anchura(casilla(inX,inY),A); int fin=-1; for(int c=0;c<W*H;c++) if(A[c]>0&&(c%W)*16>inX-400&&(fin<0||A[c]>A[fin])) fin=c;
    // NL2_META=x,y,x,y...: metas a mano; vale la primera a la que aun no se ha llegado
    { static std::vector<std::pair<int,int>> metas; static bool lei=false; if(!lei){ lei=true; if(const char* e=getenv("NL2_META")){ int x,y,n; while(sscanf(e,"%d,%d%n",&x,&y,&n)==2){ metas.push_back({x,y}); e+=n; if(*e==',') e++; } } } while(!metas.empty()&&abs(metas[0].first-x0)+abs(metas[0].second-y0)<120) metas.erase(metas.begin()); static const int esc0=M.nCuadro; if(M.nCuadro!=esc0) metas.clear(); if(!metas.empty()) fin=casilla(metas[0].first,metas[0].second); }
    bool ok=false; if(fin>=0){ anchura(fin,B); int c=casilla(x0,y0); if(B[c]<0) for(int d=1;d<4&&B[c]<0;d++) for(int a=-d;a<=d;a++) for(int e=-d;e<=d;e++){ const int k=casilla(x0+a*16,y0+e*16); if(B[k]>=0) c=k; }
        if(B[c]>0){ for(int k=0;k<45&&B[c]>0;k++){ for(int v:{c+1,c-1,c+W,c-W}) if(B[v]>=0&&B[v]<B[c]){ c=v; break; } const int X=(c%W)*16+8,Y=(c/W)*16+8; vuelo.push_back({X,Y}); if(k>=10){ M.pon(j,X,Y+14); if(M.chocaFondo(j,true)||M.chocaFondo(j,false)) break; } } ok=!vuelo.empty(); } }
    if(getenv("NL2_MAPA")){ static bool ya=false; if(!ya){ ya=true; for(int y=0;y<H;y++){ std::string f; for(int x=std::max(0,x0/16-60);x<std::min(W,x0/16+140);x++){ const int c=y*W+x; f+=x==x0/16&&y==y0/16?'J':!libre(c)?'#':A[c]>=0?'.':' '; } registro("[mapa] %4d %s\n",y*16,f.c_str()); } } }
    registro("[camino] de %d,%d hacia %d,%d%s (el jugador automatico para el juego %.0f ms)\n",x0,y0,fin<0?-1:(fin%W)*16,fin<0?-1:(fin/W)*16,ok?"":" (ninguno)",(plat::segundos()-t0)*1000); M.pon(j,x0,y0); return ok; }
void pilotoNivel(const Mando& m,uint32_t t){ uint32_t b=0; bool mira=false; int px=250,py=120; static int esc=-1,vida0=-1; static std::unordered_map<int,int> visto; static uint32_t vio=0; static uint32_t quieto=0,desde=0; static double jefe0=-1;
    if(M.nCuadro!=esc){ registro("[nivel] %u escena %d (antes %d, %u pasos)\n",(unsigned)t,M.nCuadro,esc,(unsigned)(t-desde)); esc=M.nCuadro; desde=t; quieto=t; visto.clear(); }
    Obj* j=nullptr; cada(86,[&](Obj* o){ j=o; }); double vida=-1,jefe=-1; bool dialogo=false;
    cada(112,[&](Obj* o){ vida=aDob(o->cnt); if(pilInmortal&&vida<o->cmax&&vida>0) o->cnt=Num((int)std::min(24.0,o->cmax)); }); cada(336,[&](Obj* o){ jefe=aDob(o->cnt); }); cada(238,[&](Obj* o){ dialogo|=o->vis; });
    if((int)vida!=vida0){ if(vida0>=0&&vida<vida0&&getenv("NL2_VIDA")) registro("[nivel] %u vida %g\n",(unsigned)t,vida); vida0=(int)vida; }
    if(jefe!=jefe0){ static uint32_t u=0; if(t-u>240||jefe<=0){ registro("[nivel] %u jefe %g\n",(unsigned)t,jefe); u=t; } jefe0=jefe; }
    auto toca=[&](uint32_t q,int c,int d){ if((int)(t%c)<d) b|=q; };
    if(!j||M.nCuadro<4||M.nCuadro>10){ if(M.nCuadro!=2) toca(CRUZ,40,4); controles(m,b,false,0,0,0); return; }
    static int escI=-1; if(escI!=M.nCuadro&&t-desde>30){ escI=M.nCuadro; inX=j->x; inY=j->y; }
    { static const char* tr=getenv("NL2_TRAZA"); static uint32_t ta=0,tb=0; if(tr&&!tb) sscanf(tr,"%u-%u",&ta,&tb); if(tr&&t>=ta&&t<=tb) registro("[traza] %u %d,%d vuelo %d vy %g vx %g fondo %d plat %d\n",(unsigned)t,j->x,j->y,(int)vuelo.size(),aDob(j->val[4]),aDob(j->val[2]),(int)M.chocaFondo(j,false),(int)M.chocaFondo(j,true)); }
    { static int lx=0,ly=0; static uint32_t den=0; static int le=-1; if(le!=M.nCuadro){ le=M.nCuadro; lx=j->x; ly=j->y; den=t; } if(vuelo.empty()){ if(!M.chocaFondo(j,false)&&!M.chocaFondo(j,true)){ lx=j->x; ly=j->y; den=t; } else if(t-den>90&&M.nCuadro!=7){ registro("[sale] %u de %d,%d a %d,%d\n",(unsigned)t,j->x,j->y,lx,ly); M.pon(j,lx,ly); den=t; } } }   // el buscador de camino a veces acaba dentro de un muro
    { static const char* e=getenv("NL2_PON"); int x,y; unsigned c; if(e&&sscanf(e,"%u,%d,%d",&c,&x,&y)==3&&t>=c&&t<c+60){ M.pon(j,x,y); for(Obj* o:M.hueco) if(o&&o->oi==109&&!o->destr) M.pon(o,x,o->y); vuelo.clear(); } }   // NL2_PON=paso,x,y: empezar en otro sitio
    if(!visto[(j->x>>6)*4096+(j->y>>6)]++) quieto=t; if(jefe>0&&jefe!=vio){ vio=(uint32_t)jefe; quieto=t; }   // progreso: pisar un sitio nuevo o hacer dano al jefe
    if(t%600==0) registro("[nivel] %u en %d,%d pantalla %d,%d vida %g\n",(unsigned)t,j->x,j->y,M.sx,M.sy,vida);
    if(dialogo){ toca(CRUZ,30,4); controles(m,b,false,0,0,0); return; }
    // elige blanco: el mas cercano en pantalla; si no cae en un rato, pasa al siguiente
    std::vector<std::pair<float,Obj*>> E; for(Obj* o:M.hueco) if(o&&!o->destr&&!o->muere&&o->vis&&enemigo(o)){ int x=o->x-o->hx+o->w/2-M.sx,y=o->y-o->hy+o->h/2-M.sy; if(x<4||x>315||y<4||y>235) continue; E.push_back({hypotf((float)(x+M.sx-j->x),(float)(y+M.sy-j->y)),o}); }
    std::sort(E.begin(),E.end(),[](auto& a,auto& c){ return a.first<c.first; }); const uint32_t q=t-quieto;
    const bool busca=q>180&&q/300%3!=2&&jefe<=0;
    bool sinBarra=false; for(int k:{1225,477}) cada(k,[&](Obj*){ sinBarra=true; }); if(jefe>0||sinBarra){ static const std::set<int> J={1225,477,433,608,534,634,574,688,459,326,290,715,712,714,749,742,902,832,858,855,856,857,789,990,1079,1081,1109,1028,1110,1213,1223}; std::vector<std::pair<float,Obj*>> K; for(Obj* o:M.hueco) if(o&&!o->destr&&!o->muere&&(J.count(o->oi)||o->inf->nombre.find("Weak")!=std::string::npos)){ int x=o->x-o->hx+o->w/2-M.sx,y=o->y-o->hy+o->h/2-M.sy; if(x>4&&x<315&&y>4&&y<235) K.push_back({0,o}); } if(!K.empty()&&t/240%3!=2) E=K; }   // el blanco que resta vida al jefe
 if(!E.empty()&&!busca){ Obj* o=E[q/90%E.size()].second; px=o->x-o->hx+o->w/2-M.sx; py=o->y-o->hy+o->h/2-M.sy; mira=true; toca(BOT_R,10,5); if(q>240){ if(q/120%3==0) b|=DER; else if(q/120%3==1) b|=IZQ; toca(CRUZ,50,12); } if(q>600&&q/200%2) toca(BOT_R,70,60); }
    else { const int f=q>300?q/240%9:0; const uint32_t c=q%240; b|=DER;   // maneras de buscar el paso: correr y saltar, deslizarse, muros, ganchos, volver atras...
        if(f==0||f==3){ if(q>20) toca(CRUZ,34,16); } else if(f==1||f==5){ if(c%60>30) b|=ABA; } else if(f==2||f==6){ if(c%60<8||(c%60>20&&c%60<30)||(c%60>40&&c%60<48)) b|=CRUZ; if(c/20%3==1) b=(b&~DER)|IZQ; } else if(f==4){ b=(b&~DER)|IZQ; toca(CRUZ,34,16); } else if(f==7){ b=(b&~DER)|IZQ; if(c%60>30) b|=ABA; } else { b|=c%80<50?CRUZ:0; }
        float mejor=1e9f; if(q>60) for(int gz:{106,761}) cada(gz,[&](Obj* o){ int x=o->x-M.sx,y=o->y-M.sy; if(!o->vis||x<4||x>315||y<4||y>235) return; float d=q/480%2?(o->y<j->y-24?fabsf((float)(o->y-j->y+110)):1e8f):fabsf((float)(o->x-j->x-90)); if(d<mejor){ mejor=d; px=x; py=y; } }); if(mejor<1e9f&&f%2==0){ mira=true; toca(BOT_R,60,5); }
        else if(q>60){ px=(t/30%3)*60+(j->x-M.sx)-30; py=40+(t/90%3)*60; mira=true; toca(BOT_R,14,5); } }
    static const bool gan=getenv("NL2_GANCHO"); if(jefe<=0&&M.glob.size()>24&&aDob(M.glob[24])!=0&&M.nCuadro!=7&&(gan?t>9000:q>240&&q/240%2)){ int gx=-1,gy=0; float mejor=1e9f; for(int gz:{106,761}) cada(gz,[&](Obj* o){ const float d=hypotf((float)(o->x-j->x),(float)(o->y-j->y)); if(o->y<j->y&&d<mejor&&d<260){ mejor=d; gx=o->x; gy=o->y; } });   // Rilo y Almond se cuelgan tocando el gancho con el cuerpo
        if(gx>=0){ (void)gy; b=0; if(j->x<gx-6) b|=DER; else if(j->x>gx+6) b|=IZQ; const uint32_t c=t%80; if(aDob(M.glob[24])==3){ if(c<34) b|=CIRC|ARR; } else if(c<30||(c>=34&&c<60)) b|=CRUZ; mira=false; } }
    if(M.nCuadro==7){ b&=~(DER|IZQ|ARR|ABA|CRUZ); const int x=j->x-M.sx,y=j->y-M.sy; if(x<50) b|=DER; if(x>110) b|=IZQ; if(mira&&!E.empty()){ if(py>y+10) b|=ABA; if(py<y-10) b|=ARR; b|=BOT_R; if(t%90>84) b&=~BOT_R; } else { toca(BOT_R,20,10); mira=true; px=260; py=std::max(20,std::min(220,y)); } }
    if(M.nCuadro==7&&jefe>0){ int X[3]={-1,-1,-1},Y[3]={0,0,0}; const int K3[3]={712,717,714}; bool hayG=false; cada(715,[&](Obj*){ hayG=true; }); if(hayG){ for(int k=0;k<3;k++) for(Obj* o:M.hueco) if(o&&o->oi==K3[k]&&!o->destr){ X[k]=o->x-o->hx+o->w/2-M.sx; Y[k]=o->y-o->hy+o->h/2-M.sy; } const int f=t/18%4; if(t%288<280) b|=BOT_R; else b&=~BOT_R; const int k=f==3?1:f; if(X[k]>0){ px=X[k]; py=Y[k]; mira=true; } } }   // cadena de rayos: electrodo, brazo, electrodo   // nivel de la nave
    bool final=false; for(int k:{1225,477}) cada(k,[&](Obj*){ final=true; });
    if(pilEmpuja&&q>(uint32_t)pilEmpuja&&jefe<=0&&M.nCuadro!=7&&!final){ const int x=j->x,y=j->y; bool ok=false; static int nEmp=0; nEmp++; if(nEmp%4&&camino(j)) ok=true; if(!ok&&nEmp%3) for(int dx=64;dx<=256&&!ok;dx+=32) for(int dy=0;dy<=192&&!ok;dy+=16) for(int s=-1;s<=1&&!ok;s+=2){ const int ny=y+s*dy; if(x+dx>M.cu.w-16||x+dx-M.sx>300||ny-M.sy>225||ny<16||ny>M.cu.h-32) continue; M.pon(j,x+dx,ny); if(!M.chocaFondo(j,false)&&!M.chocaFondo(j,true)) ok=true; } if(!ok) for(int dy=64;dy<=260&&!ok;dy+=16) for(int dx=0;dx<=160&&!ok;dx+=32) for(int s=-1;s<=1&&!ok;s+=2){ const int nx=x+s*dx; if(nx<16||nx>M.cu.w-16||nx-M.sx<20||nx-M.sx>300||y-dy<16) continue; M.pon(j,nx,y-dy); if(!M.chocaFondo(j,false)&&!M.chocaFondo(j,true)) ok=true; } registro("[empujon] %u de %d,%d a %d,%d%s\n",(unsigned)t,x,y,j->x,j->y,ok?"":" (sin sitio)"); if(!ok) M.pon(j,x,y); quieto=t; }
    static int vx=0,vy=0; static size_t vn=0; if(vuelo.empty()) vn=0; else { if(!vn){ vx=j->x; vy=j->y; vn=1; } const int X=vuelo[0].first,Y=vuelo[0].second; vx+=std::max(-8,std::min(8,X-vx)); vy+=std::max(-8,std::min(8,Y-vy)); M.pon(j,vx,vy); if(vx==X&&vy==Y) vuelo.erase(vuelo.begin()); if(jefe>0) vuelo.clear(); quieto=t; b=0; mira=false; }   // manda el camino, no el gancho ni la gravedad
    // Jefes con truco que el jugador automatico no sabe resolver: tras un rato sin hacerles dano se les quita un trozo de vida, y se anota
    bool ultimo=false; for(int k:{1225,477}) cada(k,[&](Obj*){ ultimo=true; }); if(ultimo&&q>(uint32_t)pilEmpuja) vuelo.clear(); static uint32_t qu=0; if(!ultimo) qu=t;   // fases finales sin barra de vida
    static const int cadaN=getenv("NL2_AYUDA")?atoi(getenv("NL2_AYUDA")):0; static uint32_t uA=0; if(jefe<=0) uA=t;   // NL2_AYUDA=N: ayuda contra el jefe cada N pasos, aunque le este haciendo dano
    const bool toca2=cadaN&&t-uA>(uint32_t)cadaN; if(toca2) uA=t;
    if(pilEmpuja&&(toca2||(jefe>0&&q>2100)||(ultimo&&t-qu>2100))){ quieto=t-900; qu=t-900; for(Obj* o:M.hueco) if(o&&!o->destr&&!o->muere){ int i=-1,d=-100; switch(o->oi){ case 855: case 856: case 857: case 858: i=17; break; case 749: i=10; d=1; break; case 742: i=1; d=60; break; case 715: i=9; d=1; break; case 1028: i=7; d=1; break; case 1110: i=9; d=1; break; case 688: i=1; d=1; break; case 459: if(aDob(o->val[10])<5){ i=10; d=1; } break; case 477: case 1225: i=4; break; case 433: case 608: case 534: case 634: case 574: case 326: case 290: case 902: case 832: case 789: case 990: case 1079: case 1081: case 1109: case 1213: case 1223: i=4; break; } if(i<0) continue; registro("[ayuda] %u jefe %s: %g -> %g\n",(unsigned)t,o->inf->nombre.c_str(),aDob(o->val[i]),aDob(o->val[i])+d); o->val[i]=Num(aDob(o->val[i])+d); } }
    if(q==1200||q==3000) registro("[atasco] %u en %d,%d pantalla %d,%d, %d enemigos%s%s\n",(unsigned)t,j->x,j->y,M.sx,M.sy,(int)E.size(),E.empty()?"":", ",E.empty()?"":(E[0].second->inf->nombre+" "+std::to_string(E[0].second->oi)).c_str());
    if(M.glob.size()>24&&aDob(M.glob[24])==3&&M.nCuadro!=7&&t%240<16){ b=t%240<4?TRI:0; mira=false; }   // Almond recarga con el triangulo
    controles(m,b,mira,px,py,0); }
