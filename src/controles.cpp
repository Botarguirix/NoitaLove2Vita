// Los botones, sticks, tactil, panel trasero y giro de la Vita se convierten en las teclas y el raton que esperan las reglas del original.
#include "motor.h"
#include "plat.h"
#include "mods.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
using namespace plat;
enum { E_TITULO=1,E_TUTORIAL=2,E_NIVEL1=4,E_FINAL=10,E_SUPERADO=11,E_GAMEOVER=12,E_ESCENAS=13,E_RECORDS=14 };   // escenas del juego
enum { O_SEGUIR=186,O_SALTAR=238,O_SI=337,O_NO=338 };                                                        // «sigue», «SKIP» y «Yes» de la pausa
static const int OPCIONES[]={71,72,79,80,83,1242,1243,1249,1269,1271,1272,1273,1274,337,338,1330,1336};       // lo que en el original se pulsa con el raton
static float fx=160,fy=120;
static void pulsa(int k,bool v){ Entrada& e=M.ent; if(v&&!e.tecla[k]){ e.tecla[k]=1; e.pulsada[k]=M.tic+1; e.alguna=true; } else if(!v) e.tecla[k]=0; }
template<class F> static void cada(int oi,F f){ for(Obj* o:M.hueco) if(o&&o->oi==oi&&o->vis&&!o->destr&&!o->muere) f(o); }
// En «Game Over» los recuadros de las opciones no se ven hasta tener la mira encima; el 4 y el 5 (Yes, No) valen cuando se ven sus letras (1276)
template<class F> static void opcion(int oi,F f){ if(oi<1269||oi>1274||M.nCuadro!=E_GAMEOVER){ cada(oi,f); return; } bool conf=false; cada(1276,[&](Obj*){ conf=true; }); if((oi>=1273)==conf) for(Obj* o:M.hueco) if(o&&o->oi==oi&&!o->destr&&!o->muere) f(o); }
static bool hay(int oi){ bool r=false; cada(oi,[&](Obj*){ r=true; }); return r; }
static void centro(const Obj* o,float& x,float& y){ x=(float)(o->x-o->hx+o->w/2-M.sx); y=(float)(o->y-o->hy+o->h/2-M.sy); }
// Con la mira fuera de todas las opciones, el boton la lleva a la mas cercana en vez de pulsar en el vacio. Dice si la ha movido
static bool acerca(){ float bx=0,by=0,mejor=1e9f; bool encima=false; for(int oi:OPCIONES) opcion(oi,[&](Obj* o){ float x,y; centro(o,x,y); if(x<0||y<0||x>=320||y>=240) return; const float a=fabsf(x-fx),b=fabsf(y-fy); if(a<=o->w/2.f+2&&b<=o->h/2.f+2) encima=true; if(a+2*b<mejor){ mejor=a+2*b; bx=x; by=y; } }); if(encima||mejor>=1e9f) return false; fx=bx; fy=by; return true; }
// De opcion en opcion: la mas cercana hacia ese lado, contando el doble lo que se desvia
static void salta(int dx,int dy){ float bx=0,by=0,mejor=1e9f; for(int oi:OPCIONES) opcion(oi,[&](Obj* o){ float x,y; centro(o,x,y); if(x<0||y<0||x>=320||y>=240) return; float a=(x-fx)*dx+(y-fy)*dy,l=fabsf((x-fx)*dy)+fabsf((y-fy)*dx); if(a<4) return; float d=a+2*l; if(d<mejor){ mejor=d; bx=x; by=y; } }); if(mejor<1e9f){ fx=bx; fy=by; } }
// Ayudas de punteria: el enemigo o gancho mas cercano a la mira, a menos de esa distancia de su borde
bool enemigo(const Obj* o);
static bool cerca(float radio,float& bx,float& by,bool& dentro){ float mejor=1e9f; dentro=false; for(Obj* o:M.hueco) if(o&&o->vis&&!o->destr&&!o->muere&&(o->oi==106||o->oi==761||enemigo(o))){ float x,y; centro(o,x,y); if(x<0||y<0||x>319||y>239) continue; const float a=std::min(o->w/2.f,16.f),h=std::min(o->h/2.f,16.f),d=hypotf(std::max(0.f,fabsf(x-fx)-a),std::max(0.f,fabsf(y-fy)-h)),k=d+.1f*hypotf(x-fx,y-fy); if(d<=radio&&k<mejor){ mejor=k; bx=x; by=y; dentro=d<=0; } } return mejor<1e9f; }
// Fallo del juego original: con Almond, al seguir desde el segundo punto de control del nivel 6, ninguna regla abre la pantalla tras vencer al
// robot (Xoda y Rilo si la tienen) y la partida se queda encerrada. Se pone el mismo limite que usan ellos: ancho del nivel menos 176.
static void arreglaNivel6(){ if(M.nCuadro!=9) return; bool libre=false; cada(149,[&](Obj* o){ libre=libre||aDob(o->val[0])==8; });
    if(libre) for(Obj* o:M.hueco) if(o&&o->oi==109&&!o->destr&&aDob(o->val[3])==5264){ o->val[3]=Num(8120-176); registro("[arreglo] nivel 6: se abre el paso tras el robot\n"); } }
void controles(const Mando& m,uint32_t b,bool prueba,int px,int py,int pb){ arreglaNivel6(); Entrada& e=M.ent; e.alguna=false; e.clic=0; static uint32_t antes=0; const uint32_t nuevo=b&~antes; antes=b; const int es=M.nCuadro; static int escena=-1;
    const bool nivel=es>=E_NIVEL1&&es<=E_FINAL,pausa=nivel&&!M.glob.empty()&&aDob(M.glob[0])!=0,menu=es==E_TITULO||es==E_SUPERADO||es==E_GAMEOVER||es==E_RECORDS||(pausa&&hay(O_SI)),dialogo=!menu&&(es==E_ESCENAS||hay(O_SALTAR));
    static uint32_t retenido=0; if(menu) retenido=b; else retenido&=b; const uint32_t j=menu?0:b&~retenido;   // lo pulsado en un menu no pasa al juego hasta soltarlo
    pulsa(37,j&IZQ); pulsa(39,j&DER); pulsa(38,j&(ARR|CRUZ)); pulsa(40,j&ABA); pulsa(13,b&START||(es==E_SUPERADO&&b&CRUZ)); pulsa(27,(b&START&&es==E_TUTORIAL)||(b&CIRC&&(pausa||es==E_RECORDS||es==E_SUPERADO)));
    e.jug=(e.tecla[38]?1:0)|(e.tecla[40]?2:0)|(e.tecla[37]?4:0)|(e.tecla[39]?8:0);
    // ---- mira
    static int gd=0,gn=0; static float gx0=0,gy0=0; if(escena!=es){ escena=es; gn=0; if(es==E_TITULO){ fx=160; fy=100; } }
    if(!gn){ if((int)fx!=e.ratX) fx=(float)e.ratX; if((int)fy!=e.ratY) fy=(float)e.ratY; }   // el juego puede mover la mira
    auto zona=[](float v){ float a=fabsf(v); return a<.18f?0.f:(v<0?-1.f:1.f)*(a-.18f)/.82f; }; float rx=zona(m.rx),ry=zona(m.ry),k=(2.f+mods.puntero*1.2f)*(.35f+.65f*sqrtf(rx*rx+ry*ry)); const bool ayuda=mods.ayuda&&(nivel||es==E_TUTORIAL)&&!menu&&!pausa&&!dialogo; if(ayuda&&(rx||ry)){ float x,y; bool d; if(cerca(6,x,y,d)) k*=.55f; } fx+=rx*k; fy+=ry*k;
    if(mods.giro&&!menu){ static const float G[4]={0,2.f,3.5f,5.5f}; fx-=m.gy*G[mods.giro]; fy-=m.gx*G[mods.giro]; }
    bool izq=j&(CUAD|BOT_R),der=j&BOT_L; static float ux=-1,uy=-1; static bool mb0=false;
    if(m.mx!=ux||m.my!=uy||(m.mb&&!mb0)){ float h=mods.pantalla==1?480.f:544.f,w=mods.pantalla==1?640.f:mods.pantalla==2?960.f:h*4/3; if(ux>=0){ fx=(m.mx-(960-w)/2)*320/w; fy=(m.my-(544-h)/2)*240/h; } ux=m.mx; uy=m.my; } static int espera=0; static bool pend=false,fijo=false; if(m.mb&&!mb0){ espera=2; pend=true; } mb0=m.mb; if(m.mb&1) izq=true; if(m.mb&2) der=true;
    static bool pregunta=false; const bool preg=pausa&&hay(O_SI); if(preg&&(!pregunta||nuevo&CIRC)){ cada(O_NO,[&](Obj* o){ centro(o,fx,fy); }); if(pregunta) izq=true; } pregunta=preg;   // «Save Checkpoint and Quit?»: empieza en No, y el circulo es No
    if(menu){ if(nuevo&ARR) salta(0,-1); if(nuevo&ABA) salta(0,1); if(nuevo&IZQ) salta(-1,0); if(nuevo&DER) salta(1,0); static bool movida=false; if(!(b&CRUZ)) movida=false; else if(nuevo&CRUZ) movida=acerca(); if((b&CRUZ&&!movida)||b&(CUAD|BOT_R)) izq=true; }
    if(!menu&&b&CRUZ){ if(dialogo) izq=true; if(es==E_TUTORIAL) cada(O_SEGUIR,[&](Obj* o){ centro(o,fx,fy); izq=true; }); }
    if(!izq&&!pend) fijo=false;
    if(ayuda&&!gn&&(izq||pend)&&!fijo&&!e.tecla[1]){ fijo=true; float x,y; bool d; if(cerca(14,x,y,d)&&!d){ fx=x; fy=y; espera=2; pend=true; } }   // un golpe o un toque que casi acierta, acierta
    if(espera){ espera--; izq=false; } else if(pend){ izq=true; pend=false; }   // el juego necesita ver la mira en su sitio antes del golpe: colgarse de un gancho con un solo toque
    if(prueba){ fx=(float)px; fy=(float)py; if(pb&1) izq=true; if(pb&2) der=true; }
    fx=std::max(0.f,std::min(319.f,fx)); fy=std::max(0.f,std::min(239.f,fy)); e.ratX=(int)fx; e.ratY=(int)fy;
    // ---- especiales: boton derecho y un tiron de mas de 40 puntos, como pide el original; luego la mira vuelve a su sitio
    static bool usado=false; if(!(b&CIRC)) usado=false; int q=0; if(!menu&&!pausa&&!dialogo){ if(nuevo&TRI) q=ARR; else if(j&CIRC&&!usado&&b&(IZQ|DER|ARR|ABA)){ q=b&IZQ?IZQ:b&DER?DER:b&ARR?ARR:ABA; usado=true; } else if(m.gesto) q=m.gesto; } if(gn&&(menu||pausa)) gn=0;
    static int rec=0; static float ry0=0; if(q&&!gn&&M.glob.size()>24&&aDob(M.glob[24])==3&&es!=7&&es!=E_TUTORIAL){ if(nuevo&TRI&&!rec){ rec=5; ry0=fy; } q=0; }   // Almond: el triangulo recarga (el original pide llevar la mira al borde de abajo)
    if(q&&!gn){ gd=q; gn=1; gx0=fx; gy0=fy; }
    if(rec){ rec--; fy=rec?239.f:ry0; e.ratY=(int)fy; der=false; }
    // Almond se levanta a si mismo: el original pide el boton derecho justo encima de el y arrastrar. Con el circulo mantenido y una direccion se hace solo
    static int car=0; static float cx0=0,cy0=0; if(j&CIRC&&nivel&&!pausa&&!dialogo&&es!=7&&M.glob.size()>24&&aDob(M.glob[24])==3){ float x=-1,y=0; cada(179,[&](Obj* o){ centro(o,x,y); });
        if(x>=0){ if(!car){ cx0=fx; cy0=fy; } car++; float dx=0,dy=0; if(car>4){ dx=b&IZQ?-44.f:b&DER?44.f:0.f; dy=b&ARR?-44.f:b&ABA?44.f:0.f; } fx=std::max(0.f,std::min(319.f,x+dx)); fy=std::max(0.f,std::min(230.f,y+dy)); e.ratX=(int)fx; e.ratY=(int)fy; izq=false; der=car>2; } }
    else if(car){ car=0; fx=cx0; fy=cy0; e.ratX=(int)fx; e.ratY=(int)fy; }
    if(gn){ const int d=gn>=3?52:0; e.ratX=(int)gx0+(gd==IZQ?-d:gd==DER?d:0); e.ratY=(int)gy0+(gd==ARR?-d:gd==ABA?d:0); der=gn<=5; if(++gn>7){ gn=0; e.ratX=(int)gx0; e.ratY=(int)gy0; fx=gx0; fy=gy0; } }
    if(izq&&!e.tecla[1]) e.clic|=1; if(der&&!e.tecla[2]) e.clic|=2; pulsa(1,izq); pulsa(2,der); }
void controlesLista(){ for(int oi:OPCIONES) opcion(oi,[&](Obj* o){ float x,y; centro(o,x,y); registro("[opcion] %d %s en %.0f,%.0f (%dx%d)\n",oi,o->inf->nombre.c_str(),x,y,o->w,o->h); }); }
// --piloto: recorre el tutorial solo con botones de la Vita, haciendo lo que pide cada cartel (pruebas)
void piloto(const Mando& m,uint32_t t){ uint32_t b=0; bool mira=false; int px=0,py=0,paso=-1; static int ult=-1; static uint32_t desde=0; cada(149,[&](Obj* o){ paso=(int)aDob(o->val[1]); }); if(paso/50!=ult/50){ registro("[piloto] %u leccion %d\n",(unsigned)t,paso); ult=paso; desde=t; }
    float jx=160; cada(86,[&](Obj* o){ jx=(float)(o->x-M.sx); }); auto a=[&](int oi,bool lejos){ float mejor=-1e9f; cada(oi,[&](Obj* o){ float x,y; centro(o,x,y); if(x<4||x>315||y<4||y>235) return; float d=lejos?fabsf(x-jx):-fabsf(x-jx); if(d>mejor){ mejor=d; px=(int)x; py=(int)y; mira=true; } }); }; auto toca=[&](uint32_t q,int cada_,int dura){ if((int)(t%cada_)<dura) b|=q; };
    if(M.nCuadro==E_TUTORIAL){ if(hay(O_SEGUIR)) toca(CRUZ,40,4); else if(paso==251) b|=t/60%2?IZQ:DER; else if(paso==401) toca(CRUZ,60,6); else if(paso==501) toca(ABA,60,20); else if(paso==651){ b|=t/240%2?IZQ:DER; toca(CRUZ,22,8); }
        else if(paso==801){ a(106,false); toca(BOT_R,30,4); } else if(paso==901) toca(CRUZ,60,6); else if(paso==1001||paso==1002){ a(150,false); toca(BOT_R,16,5); } else if(paso==1151){ a(150,true); toca(BOT_R,30,4); }
        else if(paso==1601){ int f=t%360; if(f<120){ if(f<12) b|=CIRC|DER; } else if(f<240){ if(f<132) b|=CIRC|IZQ; } else if(f<246) b|=TRI; } else if(paso==2201){ px=300; py=100; mira=true; toca(BOT_R,220,150); } else if(paso==2351){ int f=(t-desde)%260; if(f<5) a(167,true); else a(167,false); if(f>0&&f<100) b|=BOT_R; if(f>70){ px=160; py=60; mira=true; } } else if(paso==2501){ px=220; py=150; mira=true; toca(BOT_L,60,6); } else if(paso>=3000) toca(START,60,4); }
    controles(m,b,mira,px,py,0); }
