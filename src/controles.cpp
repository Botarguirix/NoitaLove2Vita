// Los botones, sticks, tactil, panel trasero y giro de la Vita se convierten en las teclas y el raton que esperan las reglas del original.
#include "motor.h"
#include "plat.h"
#include "mods.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
using namespace plat;
enum { E_TITULO=1,E_TUTORIAL=2,E_NIVEL1=4,E_FINAL=10,E_SUPERADO=11,E_GAMEOVER=12,E_RECORDS=14 };   // escenas del juego
enum { O_SEGUIR=186,O_SALTAR=238,O_SI=337 };                                                        // «sigue», «SKIP» y «Yes» de la pausa
static const int OPCIONES[]={71,72,79,80,83,1242,1243,1249,1269,1271,1272,1273,1274,337,338};       // lo que en el original se pulsa con el raton
static float fx=160,fy=120;
static void pulsa(int k,bool v){ Entrada& e=M.ent; if(v&&!e.tecla[k]){ e.tecla[k]=1; e.pulsada[k]=M.tic+1; e.alguna=true; } else if(!v) e.tecla[k]=0; }
template<class F> static void cada(int oi,F f){ for(Obj* o:M.hueco) if(o&&o->oi==oi&&o->vis&&!o->destr&&!o->muere) f(o); }
static bool hay(int oi){ bool r=false; cada(oi,[&](Obj*){ r=true; }); return r; }
static void centro(const Obj* o,float& x,float& y){ x=(float)(o->x-o->hx+o->w/2-M.sx); y=(float)(o->y-o->hy+o->h/2-M.sy); }
// De opcion en opcion: la mas cercana hacia ese lado, contando el doble lo que se desvia
static void salta(int dx,int dy){ float bx=0,by=0,mejor=1e9f; for(int oi:OPCIONES) cada(oi,[&](Obj* o){ float x,y; centro(o,x,y); if(x<0||y<0||x>=320||y>=240) return; float a=(x-fx)*dx+(y-fy)*dy,l=fabsf((x-fx)*dy)+fabsf((y-fy)*dx); if(a<4) return; float d=a+2*l; if(d<mejor){ mejor=d; bx=x; by=y; } }); if(mejor<1e9f){ fx=bx; fy=by; } }
void controles(const Mando& m,uint32_t b,bool prueba,int px,int py,int pb){ Entrada& e=M.ent; e.alguna=false; e.clic=0; static uint32_t antes=0; const uint32_t nuevo=b&~antes; antes=b; const int es=M.nCuadro; static int escena=-1;
    const bool nivel=es>=E_NIVEL1&&es<=E_FINAL,pausa=nivel&&!M.glob.empty()&&aDob(M.glob[0])!=0,menu=es==E_TITULO||es==E_SUPERADO||es==E_GAMEOVER||(pausa&&hay(O_SI)),dialogo=!menu&&hay(O_SALTAR);
    static uint32_t retenido=0; if(menu) retenido=b; else retenido&=b; const uint32_t j=menu?0:b&~retenido;   // lo pulsado en un menu no pasa al juego hasta soltarlo
    pulsa(37,j&IZQ); pulsa(39,j&DER); pulsa(38,j&(ARR|CRUZ)); pulsa(40,j&ABA); pulsa(13,b&START||(es==E_SUPERADO&&b&CRUZ)); pulsa(27,(b&START&&es==E_TUTORIAL)||(b&CIRC&&(pausa||es==E_RECORDS||es==E_SUPERADO)));
    e.jug=(e.tecla[38]?1:0)|(e.tecla[40]?2:0)|(e.tecla[37]?4:0)|(e.tecla[39]?8:0);
    // ---- mira
    static int gd=0,gn=0; static float gx0=0,gy0=0; if(escena!=es){ escena=es; gn=0; if(es==E_TITULO){ fx=160; fy=100; } }
    if(!gn){ if((int)fx!=e.ratX) fx=(float)e.ratX; if((int)fy!=e.ratY) fy=(float)e.ratY; }   // el juego puede mover la mira
    auto zona=[](float v){ float a=fabsf(v); return a<.18f?0.f:(v<0?-1.f:1.f)*(a-.18f)/.82f; }; float rx=zona(m.rx),ry=zona(m.ry),k=(2.f+mods.puntero*1.2f)*(.35f+.65f*sqrtf(rx*rx+ry*ry)); fx+=rx*k; fy+=ry*k;
    if(mods.giro&&!menu){ static const float G[4]={0,2.f,3.5f,5.5f}; fx-=m.gy*G[mods.giro]; fy-=m.gx*G[mods.giro]; }
    bool izq=j&(CUAD|BOT_R),der=j&BOT_L; static float ux=-1,uy=-1; static bool mb0=false;
    if(m.mx!=ux||m.my!=uy||(m.mb&&!mb0)){ float h=mods.pantalla==1?480.f:544.f,w=mods.pantalla==1?640.f:mods.pantalla==2?960.f:h*4/3; if(ux>=0){ fx=(m.mx-(960-w)/2)*320/w; fy=(m.my-(544-h)/2)*240/h; } ux=m.mx; uy=m.my; } mb0=m.mb; if(m.mb&1) izq=true; if(m.mb&2) der=true;
    if(menu){ if(nuevo&ARR) salta(0,-1); if(nuevo&ABA) salta(0,1); if(nuevo&IZQ) salta(-1,0); if(nuevo&DER) salta(1,0); if(b&(CRUZ|CUAD|BOT_R)) izq=true; }
    if(!menu&&b&CRUZ){ if(dialogo) izq=true; if(es==E_TUTORIAL) cada(O_SEGUIR,[&](Obj* o){ centro(o,fx,fy); izq=true; }); }
    if(prueba){ fx=(float)px; fy=(float)py; if(pb&1) izq=true; if(pb&2) der=true; }
    fx=std::max(0.f,std::min(319.f,fx)); fy=std::max(0.f,std::min(239.f,fy)); e.ratX=(int)fx; e.ratY=(int)fy;
    // ---- especiales: boton derecho y un tiron de mas de 40 puntos, como pide el original; luego la mira vuelve a su sitio
    static bool usado=false; if(!(b&CIRC)) usado=false; int q=0; if(!menu&&!pausa&&!dialogo){ if(nuevo&TRI) q=ARR; else if(j&CIRC&&!usado&&b&(IZQ|DER|ARR|ABA)){ q=b&IZQ?IZQ:b&DER?DER:b&ARR?ARR:ABA; usado=true; } else if(m.gesto) q=m.gesto; } if(gn&&(menu||pausa)) gn=0;
    if(q&&!gn){ gd=q; gn=1; gx0=fx; gy0=fy; }
    if(gn){ const int d=gn>=3?52:0; e.ratX=(int)gx0+(gd==IZQ?-d:gd==DER?d:0); e.ratY=(int)gy0+(gd==ARR?-d:gd==ABA?d:0); der=gn<=5; if(++gn>7){ gn=0; e.ratX=(int)gx0; e.ratY=(int)gy0; fx=gx0; fy=gy0; } }
    if(izq&&!e.tecla[1]) e.clic|=1; if(der&&!e.tecla[2]) e.clic|=2; pulsa(1,izq); pulsa(2,der); }
void controlesLista(){ for(int oi:OPCIONES) cada(oi,[&](Obj* o){ float x,y; centro(o,x,y); registro("[opcion] %d %s en %.0f,%.0f (%dx%d)\n",oi,o->inf->nombre.c_str(),x,y,o->w,o->h); }); }
// --piloto: recorre el tutorial solo con botones de la Vita, haciendo lo que pide cada cartel (pruebas)
void piloto(const Mando& m,uint32_t t){ uint32_t b=0; bool mira=false; int px=0,py=0,paso=-1; static int ult=-1; static uint32_t desde=0; cada(149,[&](Obj* o){ paso=(int)aDob(o->val[1]); }); if(paso/50!=ult/50){ registro("[piloto] %u leccion %d\n",(unsigned)t,paso); ult=paso; desde=t; }
    float jx=160; cada(86,[&](Obj* o){ jx=(float)(o->x-M.sx); }); auto a=[&](int oi,bool lejos){ float mejor=-1e9f; cada(oi,[&](Obj* o){ float x,y; centro(o,x,y); if(x<4||x>315||y<4||y>235) return; float d=lejos?fabsf(x-jx):-fabsf(x-jx); if(d>mejor){ mejor=d; px=(int)x; py=(int)y; mira=true; } }); }; auto toca=[&](uint32_t q,int cada_,int dura){ if((int)(t%cada_)<dura) b|=q; };
    if(M.nCuadro==E_TUTORIAL){ if(hay(O_SEGUIR)) toca(CRUZ,40,4); else if(paso==251) b|=t/60%2?IZQ:DER; else if(paso==401) toca(CRUZ,60,6); else if(paso==501) toca(ABA,60,20); else if(paso==651){ b|=t/240%2?IZQ:DER; toca(CRUZ,22,8); }
        else if(paso==801){ a(106,false); toca(BOT_R,30,4); } else if(paso==901) toca(CRUZ,60,6); else if(paso==1001||paso==1002){ a(150,false); toca(BOT_R,16,5); } else if(paso==1151){ a(150,true); toca(BOT_R,30,4); }
        else if(paso==1601){ int f=t%360; if(f<120){ if(f<12) b|=CIRC|DER; } else if(f<240){ if(f<132) b|=CIRC|IZQ; } else if(f<246) b|=TRI; } else if(paso==2201){ px=300; py=100; mira=true; toca(BOT_R,220,150); } else if(paso==2351){ int f=(t-desde)%260; if(f<5) a(167,true); else a(167,false); if(f>0&&f<100) b|=BOT_R; if(f>70){ px=160; py=60; mira=true; } } else if(paso==2501){ px=220; py=150; mira=true; toca(BOT_L,60,6); } else if(paso>=3000) toca(START,60,4); }
    controles(m,b,mira,px,py,0); }
