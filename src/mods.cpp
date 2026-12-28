// Menu MODS (SELECT): pantalla, suavizado, puntero, contador e ir a una escena. El juego se queda quieto mientras esta abierto. Se guarda en partidas/mods.ini.
#include "mods.h"
#include "plat.h"
#include <cstring>
Mods mods; static bool abierto=false,ingles=false,soltar=false; static int fila=0,escena=0;
enum { F_PANT,F_SUAVE,F_PUNT,F_AYUDA,F_GIRO,F_FPS,F_ESC,F_N };
struct Aj { const char* n; int Mods::*v; int max; }; static const Aj AJ[]={{"screen",&Mods::pantalla,2},{"smooth",&Mods::suave,1},{"aimspeed",&Mods::puntero,4},{"aimhelp",&Mods::ayuda,1},{"gyro",&Mods::giro,3},{"fps",&Mods::fps,1}};
void modsInicia(){ if(FILE* f=fopen(plat::partida("mods.ini").c_str(),"rb")){ char l[80],k[40]; int v; while(fgets(l,80,f)) if(sscanf(l,"%39[a-z]=%d",k,&v)==2) for(auto& a:AJ) if(!strcmp(k,a.n)&&v>=0&&v<=a.max) mods.*a.v=v; fclose(f); } }
static void guarda(){ if(FILE* f=fopen(plat::partida("mods.ini").c_str(),"wb")){ for(auto& a:AJ) fprintf(f,"%s=%d\n",a.n,mods.*a.v); fclose(f); } }
bool modsAbierto(){ return abierto; } bool modsTraga(uint32_t b){ if(!b) soltar=false; return soltar; }   // el juego no ve los botones hasta soltarlos
bool modsPaso(uint32_t p){ if(!abierto){ if(!(p&plat::SELECT)) return false; abierto=true; escena=M.nCuadro; ingles=!plat::espanol(); sonPausaTodo(true); return true; }
    bool fin=p&(plat::SELECT|plat::CIRC); if(p&plat::ARR) fila=(fila+F_N-1)%F_N; if(p&plat::ABA) fila=(fila+1)%F_N; const bool x=p&plat::CRUZ; int d=p&plat::DER?1:p&plat::IZQ?-1:0;
    if(fila==F_ESC){ if(d) escena=(escena+M.ccn.nCuadros+d)%M.ccn.nCuadros; if(x){ M.sigCuadro=escena; fin=true; } } else { if(x) d=1; if(d){ const Aj& a=AJ[fila]; mods.*a.v=(mods.*a.v+a.max+1+d)%(a.max+1); } }
    if(fin){ abierto=false; soltar=true; guarda(); sonPausaTodo(false); } return true; }
void modsDibuja(double fps,double ms){ if(mods.fps&&!abierto){ char b[60]; snprintf(b,60,"%.0f fps  %.1f ms",fps,ms); dibLetrero(6,522,16,b,0xffffff); } if(!abierto) return;
    dibCaja(0,0,960,544,0x80000000); dibMarco(170,70,620,404); dibLetrero(206,88,32,"MODS",0x40c8ff);
    static const char* T[2][F_N]={{"Pantalla","P\xc3\xadxeles","Velocidad de la mira","Ayuda de punter\xc3\xad" "a","Giro de la consola","Contador de fps","Ir a la escena"},{"Screen","Pixels","Aim speed","Aim assist","Gyro aim","FPS counter","Go to scene"}}; static const char* P[2][3]={{"4:3 entera","P\xc3\xadxel exacto","Estirada"},{"4:3 full","Exact pixels","Stretched"}}; static const char* S[2][2]={{"duros","parejos"},{"raw","even"}}; static const char* SN[2][2]={{"no","s\xc3\xad"},{"off","on"}}; static const char* G[2][4]={{"apagado","suave","medio","fuerte"},{"off","low","medium","high"}};
    for(int i=0;i<F_N;i++){ std::string v; switch(i){ case F_PANT: v=P[ingles][mods.pantalla]; break; case F_SUAVE: v=S[ingles][mods.suave]; break; case F_PUNT: v=std::to_string(mods.puntero+1); break; case F_AYUDA: v=SN[ingles][mods.ayuda]; break; case F_GIRO: v=G[ingles][mods.giro]; break; case F_FPS: v=SN[ingles][mods.fps]; break; default: { char b[90]; snprintf(b,90,"%d %s",escena,M.ccn.nombreCuadro(escena).c_str()); v=b; } }
        uint32_t c=i==fila?0x40c8ff:0xe8e8e8; int y=140+i*39; if(i==fila){ dibCaja(192,(float)y-7,576,36,0xffe8c050); dibCaja(194,(float)y-5,572,32,0xff28587c); } dibLetrero(210,(float)y,22,T[ingles][i],c); dibLetrero(480,(float)y,22,("< "+v+" >").c_str(),c); }
    dibLetrero(210,430,18,ingles?"Left/Right: change   Cross: accept   Circle: close":"Izq./Der.: cambiar   Equis: aceptar   C\xc3\xadrculo: cerrar",0xb0b0b0); }
