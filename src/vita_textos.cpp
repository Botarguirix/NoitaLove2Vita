// Todo lo que el original dice de teclado y raton, dicho con los botones de la Vita: trozos de texto y dibujos con letras.
// Los dibujos se retocan al leerlos del archivo del usuario; aqui solo van nuestras letras y los rotulos nuevos.
#include "ccn.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <map>
static bool original(){ static const bool v=getenv("NL2_ORIGINAL")!=nullptr; return v; }   // en el PC, para comparar
// ---- textos: solo se cambian los trozos que nombran teclas
static const char* const CAMBIOS[][2]={
    {"~Left and Right Arrow Keys","~Left Stick"},{"~A and D","~D-Pad"},
    {"~W][ or ]~Up Arrow","~X][ or ]~Up"},{"~S][ or ]~Down Arrow","~Down"},{"~S][ or\r\n]~Down Arrow","~Down"},
    {"~Mouse][!","~Right Stick][!"},{"~Left Click][ one of","~Press R][ on one of"},
    {"~S/W][\r\nor ]~Up/Down Arrows","~X][\r\nor ]~Up/Down"},
    {"by clicking\r\nthe ]~Left Mouse Button","by pressing\r\n]~R][ or ]~Square"},{"by clicking the\r\n]~Left Mouse Button","by pressing\r\n]~R][ or ]~Square"},
    {"then ]~click][","then ]~press R]["},
    {"~hold the Right Mouse Button][ and\r\n]~drag the Mouse Up/Left/Right","~press Triangle][ to go up, or\r\n]~Circle + Left/Right"},
    {"~W/A/D][ or the\r\n]~Up/Left/Right Arrows","~Up/Left/Right][ or\r\n]~swipe the rear touchpad"},
    {"~Left Mouse button","~R button"},{"~holding Left Mouse","~holding R"},{"~clicking Right Mouse","~tapping L"},
    {"~pause][ with ]~Enter","~pause][ with ]~START"},{"]~quit][ the game at any point in\r\ntime with ]~Alt+F4","]~save and quit][ from\r\nthere with ]~Circle"},
    {"pressing ]~Enter","pressing ]~START"},{"~hold the Left Mouse Button","~hold R"},{"with Right Mouse","with L"}};
static size_t busca(const U16& t,const char* c){ size_t n=strlen(c); if(t.size()<n) return U16::npos; for(size_t i=0;i+n<=t.size();i++){ size_t k=0; while(k<n&&t[i+k]==(char16_t)(uint8_t)c[k]) k++; if(k==n) return i; } return U16::npos; }
void vitaTexto(U16& t){ if(original()||t.find(u'~')==U16::npos) return; for(auto& c:CAMBIOS){ size_t p; while((p=busca(t,c[0]))!=U16::npos){ U16 n; for(const char* q=c[1];*q;q++) n+=(char16_t)(uint8_t)*q; t.replace(p,strlen(c[0]),n); } } }
// ---- letra propia de 5x7 (columnas, bit 0 arriba); 1-8: equis, circulo, cuadrado, triangulo, flechas izq. der. arr. aba.
static const uint8_t L57[95][5]={{0,0,0,0,0},{0,0,0x5f,0,0},{0,7,0,7,0},{0x14,0x7f,0x14,0x7f,0x14},{0x24,0x2a,0x7f,0x2a,0x12},{0x23,0x13,8,0x64,0x62},{0x36,0x49,0x55,0x22,0x50},{0,0,7,0,0},{0,0x1c,0x22,0x41,0},{0,0x41,0x22,0x1c,0},{0x14,8,0x3e,8,0x14},{8,8,0x3e,8,8},{0,0x50,0x30,0,0},{8,8,8,8,8},{0,0x60,0x60,0,0},{0x20,0x10,8,4,2},
    {0x3e,0x51,0x49,0x45,0x3e},{0,0x42,0x7f,0x40,0},{0x42,0x61,0x51,0x49,0x46},{0x21,0x41,0x45,0x4b,0x31},{0x18,0x14,0x12,0x7f,0x10},{0x27,0x45,0x45,0x45,0x39},{0x3c,0x4a,0x49,0x49,0x30},{1,0x71,9,5,3},{0x36,0x49,0x49,0x49,0x36},{6,0x49,0x49,0x29,0x1e},{0,0x36,0x36,0,0},{0,0x56,0x36,0,0},{8,0x14,0x22,0x41,0},{0x14,0x14,0x14,0x14,0x14},{0,0x41,0x22,0x14,8},{2,1,0x51,9,6},
    {0x32,0x49,0x79,0x41,0x3e},{0x7e,0x11,0x11,0x11,0x7e},{0x7f,0x49,0x49,0x49,0x36},{0x3e,0x41,0x41,0x41,0x22},{0x7f,0x41,0x41,0x22,0x1c},{0x7f,0x49,0x49,0x49,0x41},{0x7f,9,9,9,1},{0x3e,0x41,0x49,0x49,0x7a},{0x7f,8,8,8,0x7f},{0,0x41,0x7f,0x41,0},{0x20,0x40,0x41,0x3f,1},{0x7f,8,0x14,0x22,0x41},{0x7f,0x40,0x40,0x40,0x40},{0x7f,2,0xc,2,0x7f},{0x7f,4,8,0x10,0x7f},{0x3e,0x41,0x41,0x41,0x3e},
    {0x7f,9,9,9,6},{0x3e,0x41,0x51,0x21,0x5e},{0x7f,9,0x19,0x29,0x46},{0x46,0x49,0x49,0x49,0x31},{1,1,0x7f,1,1},{0x3f,0x40,0x40,0x40,0x3f},{0x1f,0x20,0x40,0x20,0x1f},{0x3f,0x40,0x38,0x40,0x3f},{0x63,0x14,8,0x14,0x63},{7,8,0x70,8,7},{0x61,0x51,0x49,0x45,0x43},{0,0x7f,0x41,0x41,0},{2,4,8,0x10,0x20},{0,0x41,0x41,0x7f,0},{4,2,1,2,4},{0x40,0x40,0x40,0x40,0x40},
    {0,1,2,4,0},{0x20,0x54,0x54,0x54,0x78},{0x7f,0x48,0x44,0x44,0x38},{0x38,0x44,0x44,0x44,0x20},{0x38,0x44,0x44,0x48,0x7f},{0x38,0x54,0x54,0x54,0x18},{0,8,0x7e,9,2},{0x18,0xa4,0xa4,0xa4,0x7c},{0x7f,8,4,4,0x78},{0,0,0x7d,0,0},{0x20,0x40,0x40,0x3d,0},{0x7f,0x10,0x28,0x44,0},{0,0,0x7f,0,0},{0x7c,4,0x18,4,0x78},{0x7c,8,4,4,0x78},{0x38,0x44,0x44,0x44,0x38},
    {0xfc,0x24,0x24,0x24,0x18},{0x18,0x24,0x24,0x24,0xfc},{0x7c,8,4,4,8},{0x48,0x54,0x54,0x54,0x20},{4,0x3f,0x44,0x40,0x20},{0x3c,0x40,0x40,0x20,0x7c},{0x1c,0x20,0x40,0x20,0x1c},{0x3c,0x40,0x30,0x40,0x3c},{0x44,0x28,0x10,0x28,0x44},{0x1c,0xa0,0xa0,0xa0,0x7c},{0x44,0x64,0x54,0x4c,0x44},{0,8,0x36,0x41,0},{0,0,0x7f,0,0},{0,0x41,0x36,8,0},{8,4,8,0x10,8}};
static const uint8_t SIG[8][7]={{0x41,0x22,0x14,8,0x14,0x22,0x41},{0x1c,0x22,0x41,0x41,0x41,0x22,0x1c},{0x7f,0x41,0x41,0x41,0x41,0x41,0x7f},{0x60,0x58,0x46,0x41,0x46,0x58,0x60},{8,0x1c,0x2a,8,8,8,0},{8,8,8,0x2a,0x1c,8,0},{0,4,2,0x7f,2,4,0},{0,0x10,0x20,0x7f,0x20,0x10,0}};
typedef uint32_t Px;   // RGBA en memoria
struct Lam { Imagen& i; Px* p; Lam(Imagen& q):i(q),p((Px*)q.px.data()){}
    void pon(int x,int y,Px c){ if(x>=0&&y>=0&&x<i.w&&y<i.h) p[(size_t)y*i.w+x]=c; } Px de(int x,int y){ return x>=0&&y>=0&&x<i.w&&y<i.h?p[(size_t)y*i.w+x]:0; }
    Px moda(int x0,int y0,int x1,int y1){ std::map<Px,int> n; Px m=0; int k=0; for(int y=y0;y<y1;y++) for(int x=x0;x<x1;x++){ Px c=de(x,y); int v=++n[c]; if(v>k){ k=v; m=c; } } return m; }
    void caja(int x0,int y0,int x1,int y1,Px c){ for(int y=y0;y<y1;y++) for(int x=x0;x<x1;x++) pon(x,y,c); }
    // Borra las letras y deja las rayas de separacion (filas donde casi nada es fondo)
    Px limpia(int x0,int y0,int x1,int y1){ Px f=moda(x0,y0,x1,y1); for(int y=y0;y<y1;y++){ int n=0; for(int x=x0;x<x1;x++) n+=de(x,y)==f; if(n*4<x1-x0) continue; for(int x=x0;x<x1;x++) pon(x,y,f); } return f; } };
static int columnas(uint8_t c,uint8_t* o){ if(c>=1&&c<=8){ memcpy(o,SIG[c-1],7); return 7; } if(c<' '||c>126) c='?'; if(c==' '){ o[0]=o[1]=0; return 2; } const uint8_t* q=L57[c-' ']; int a=0,b=5; while(a<4&&!q[a]) a++; while(b>a+1&&!q[b-1]) b--; memcpy(o,q+a,b-a); return b-a; }
static int ancho(const char* t,int neg){ uint8_t c[7]; int w=0; for(;*t;t++) w+=columnas((uint8_t)*t,c)+1+(neg&&*t!=' '); return w?w-1:0; }
static void letras(Lam& l,int x,int y,const char* t,Px c,Px s,bool hayS,int neg=0){ for(int v=hayS?0:1;v<2;v++){ int X=x; for(const char* q=t;*q;q++){ uint8_t k[7]; int n=columnas((uint8_t)*q,k); for(int i=0;i<n;i++) for(int b=0;b<8;b++) if(k[i]>>b&1) for(int g=0;g<=neg;g++) l.pon(X+i+g+(v?0:1),y+b+(v?0:1),v?c:s); X+=n+1+(neg&&*q!=' '); } } }
static void centra(Lam& l,int x0,int x1,int y,const char* t,Px c,Px s,bool hayS,int neg=0){ letras(l,(x0+x1-ancho(t,neg))/2,y,t,c,s,hayS,neg); }
static const Px BLANCO=0xffffffff,NEGRO=0xff000000;
#define EQ "\1"
#define CI "\2"
#define CU "\3"
#define TR "\4"
struct Ren { int y; const char* a; const char* b; };   // y: punto de arriba de la letra
static void pausa(Lam& l,const Ren* r,int n,int y0,int x1=15,int x2=95){ Px f=l.moda(12,y0,224,212),c=0,s=0; { std::map<Px,int> m; for(int y=y0;y<212;y++) for(int x=12;x<90;x++) m[l.de(x,y)]++; int a=0,b=0; for(auto& k:m) if(k.first!=f){ int z=(k.first&255)+(k.first>>8&255)+(k.first>>16&255); if(z>450&&k.second>a){ a=k.second; c=k.first; } if(z<120&&k.second>b){ b=k.second; s=k.first; } } if(!c) c=BLANCO; if(!s) s=NEGRO; }
    l.limpia(10,y0,226,213); for(int i=0;i<n;i++){ letras(l,x1,r[i].y,r[i].a,c,s,true); letras(l,x2,r[i].y,r[i].b,c,s,true); }
    f=l.moda(12,222,224,232); l.caja(14,221,222,233,f); centra(l,10,226,223,"PRESS  " CI "  TO QUIT TO TITLE SCREEN",BLANCO,s,true); }
#define MOV "Stick, \5 \6"
static const Ren XODA[]={{49,MOV,"Walk"},{61,EQ " or \7","Jump and Wall Jump"},{73,"\10","Crouch (can still run)"},{85,"R or " CU,"Continuous Punching and"},{97,"","burst to an aimed enemy."},{109,"L","Place shield when the aim"},{121,"","is held still."},{133,CI " + \5 \6","Burst attack (or tap"},{145,"","\5 \6 twice)"},{157,TR,"Spin attack (or tap"},{169,"","\7 twice)"},{181,"Hold R or " CU,"Charge ball towards aim"},{193,"Hold R or " CU,"Throw towards crosshair"},{205,"by enemy",""}};
static const Ren RILO[]={{53,MOV,"Walk"},{65,EQ " or \7","Jump and Wall Jump"},{77,"\10","Crouch (\5 \6 to Slide)"},{89,"R or " CU,"Shoot where you're aiming"},{101,"Hold R or " CU,"Lock-On to enemies you"},{113,"","target, let go to shoot"},{125,"","them from anywhere"},{137,CI " + \5 \6","Burst attack (or tap"},{149,"","\5 \6 twice)"},{161,TR,"Spin attack (or tap"},{173,"","\7 twice)"},{185,"L","Place shield when the aim"},{197,"","is held still."}};
static const Ren NAVE[]={{65,"Stick, \5 \6 \7 \10","Move around"},{89,TR " or " CI " +","Burst in one of the four"},{101,"\5 \6 \10","basic directions"},{113,"R or " CU,"Hold to shoot the Combolt"},{125,"","Beam. When you hook an"},{137,"","enemy to it you draw your"},{149,"","next beam from where it"},{161,"","is before it dies"}};
static const Ren ALMOND[]={{66,MOV,"Walk"},{78,EQ " or \7","Jump"},{90,"\10","Crouch and Shield"},{102,"","(can still run)."},{114,"R or " CU,"Fire at the Crosshair."},{126,TR,"Reload (or aim at the"},{138,"","bottom of the screen)."},{150,CI " + \5 \6 \7 \10","Carry Almond as long as"},{162,"","there is energy in the aim"},{174,"","Bar (or hold L on him)."}};
// Icono pequeno: boton redondo con su simbolo
static void boton(Lam& l,int x,int y,char s,Px aro,Px tinta){ static const uint16_t R[11]={0x0f8,0x3fe,0x3fe,0x7ff,0x7ff,0x7ff,0x7ff,0x7ff,0x3fe,0x3fe,0x0f8}; for(int j=0;j<11;j++) for(int i=0;i<11;i++) if(R[j]>>i&1) l.pon(x+i,y+j,aro); uint8_t c[7]; int n=columnas((uint8_t)s,c); for(int i=0;i<n;i++) for(int b=0;b<7;b++) if(c[i]>>b&1) l.pon(x+(11-n+1)/2+i,y+2+b,tinta); }
void vitaImagen(int h,Imagen& im){ if(original()||im.px.size()!=(size_t)im.w*im.h*4) return; Lam l(im);
    switch(h){
    case 2004: pausa(l,XODA,14,47); break; case 3080: pausa(l,RILO,13,47); break; case 3218: pausa(l,NAVE,8,47); break; case 3372: pausa(l,ALMOND,10,47); break;
    case 113: case 124: { Px a=l.moda(16,2,25,14); l.caja(15,0,im.w,im.h,0); boton(l,15,2,1,a,BLANCO); break; }                      // seguir el dialogo
    case 158: case 159: { Px a=l.moda(0,3,22,14); l.caja(0,0,im.w,im.h,0); const int w=im.w; l.caja(1,3,w-1,15,a); l.caja(0,4,w,14,a); centra(l,0,w,5,h==158?"SKIP":"L + R",h==158?BLANCO:0xff50ffff,0,false,1); break; }
    case 2041: { int y=im.h/2,x0=0,x1=0; Px f=0; for(int x=0;x<im.w;x++) if(l.de(x,y)>>24){ if(!x1) x0=x; x1=x+1; } f=l.moda(x0+4,3,x1-4,im.h-3); l.caja(x0+5,3,x1-5,im.h-3,f); centra(l,x0,x1,(im.h-7)/2,"Press Any Button",BLANCO,0xff301810,true,1); break; }
    case 2908: l.caja(0,0,im.w,im.h,0); centra(l,0,im.w,0, EQ " TWICE",BLANCO,0,false); break;
    case 2980: l.caja(0,0,im.w,im.h,0); centra(l,0,im.w,1,"START to Quit",BLANCO,NEGRO,true,1); break;
    case 3012: { Px f=l.moda(8,14,176,28),t=l.moda(3,9,180,10); l.caja(6,13,im.w-8,30,f); centra(l,4,im.w-6,18,"Aim at enemies, press R to fight!",t,0,false); break; }
    case 3216: case 3376: { Px f=l.moda(2,12,im.w-2,im.h-1); const int y=11; l.caja(1,y,im.w-1,im.h-1,f); centra(l,0,im.w,y+2, EQ " to Continue!",h==3216?0xff00ffff:0xff505050,h==3216?NEGRO:0xffd0d0d0,true,1); break; }
    case 3379: l.caja(0,0,im.w,im.h,0); centra(l,0,im.w,1,"TAP x2",0xff00ffff,NEGRO,true); break;
    case 3381: l.caja(0,0,im.w,im.h,0); centra(l,0,im.w,1,CI " AND " TR,0xff00ffff,NEGRO,true); break;
    default: break; } }
