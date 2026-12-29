// Menu MODS (SELECT): mira, ayuda, giro, contador, letra e ir a una escena. La pantalla es fija (regla comun 38). El juego se queda quieto mientras esta abierto. Se guarda en partidas/mods.ini.
#include "mods.h"
#include "plat.h"
#include <cstring>
#include <algorithm>
Mods mods; static bool abierto=false,ingles=false,soltar=false; static int fila=0,escena=0;
enum { F_PUNT,F_AYUDA,F_GIRO,F_FPS,F_LETRA,F_ESC,F_N };
struct Aj { const char* n; int Mods::*v; int max; }; static const Aj AJ[]={{"aimspeed",&Mods::puntero,4},{"aimhelp",&Mods::ayuda,1},{"gyro",&Mods::giro,3},{"fps",&Mods::fps,1},{"font",&Mods::letra,99}};
// Letras: 0 = la original; luego las que viajan en el VPK y las .ttf que ponga cada uno en su carpeta de datos
struct Letra_ { std::string nombre,ruta; }; static std::vector<Letra_> letras;
static void buscaLetras(){ for(const std::string& d:{plat::recurso("fuentes/mods"),plat::guardado("fuentes")}){ std::vector<std::string> L=plat::lista(d); std::sort(L.begin(),L.end()); for(auto& n:L){ size_t p=n.rfind('.'); if(p==std::string::npos) continue; std::string e=n.substr(p); if(e!=".ttf"&&e!=".TTF") continue; std::string v=n.substr(0,p); std::replace(v.begin(),v.end(),'_',' '); if(letras.size()<99) letras.push_back({v,d+"/"+n}); } } plat::registro("[mods] %d letras para elegir\n",(int)letras.size()); }
static void ponLetra(){ if(mods.letra>(int)letras.size()) mods.letra=0; dibLetraMods(mods.letra?letras[mods.letra-1].ruta:std::string()); }
void modsInicia(){ plat::carpeta(plat::guardado("fuentes")); buscaLetras(); if(FILE* f=fopen(plat::partida("mods.ini").c_str(),"rb")){ char l[80],k[40]; int v; while(fgets(l,80,f)) if(sscanf(l,"%39[a-z]=%d",k,&v)==2) for(auto& a:AJ) if(!strcmp(k,a.n)&&v>=0&&v<=a.max) mods.*a.v=v; fclose(f); } ponLetra(); }
static void guarda(){ if(FILE* f=fopen(plat::partida("mods.ini").c_str(),"wb")){ for(auto& a:AJ) fprintf(f,"%s=%d\n",a.n,mods.*a.v); fclose(f); } }
bool modsAbierto(){ return abierto; } bool modsTraga(uint32_t b){ if(!b) soltar=false; return soltar; }   // el juego no ve los botones hasta soltarlos
bool modsPaso(uint32_t p){ if(!abierto){ if(!(p&plat::SELECT)) return false; abierto=true; escena=M.nCuadro; ingles=!plat::espanol(); sonPausaTodo(true); return true; }
    bool fin=p&(plat::SELECT|plat::CIRC); if(p&plat::ARR) fila=(fila+F_N-1)%F_N; if(p&plat::ABA) fila=(fila+1)%F_N; const bool x=p&plat::CRUZ; int d=p&plat::DER?1:p&plat::IZQ?-1:0;
    if(fila==F_ESC){ if(d) escena=(escena+M.ccn.nCuadros+d)%M.ccn.nCuadros; if(x){ M.sigCuadro=escena; fin=true; } } else if(fila==F_LETRA){ if(x) d=1; if(d){ const int n=(int)letras.size()+1; mods.letra=(mods.letra+d+n)%n; ponLetra(); } } else { if(x) d=1; if(d){ const Aj& a=AJ[fila]; mods.*a.v=(mods.*a.v+a.max+1+d)%(a.max+1); } }
    if(fin){ abierto=false; soltar=true; guarda(); sonPausaTodo(false); } return true; }
void modsDibuja(double fps,double ms){ if(mods.fps&&!abierto){ char b[60]; snprintf(b,60,"%.0f fps  %.1f ms",fps,ms); dibLetrero(6,522,16,b,0xffffff); } if(!abierto) return;
    dibCaja(0,0,960,544,0x80000000); dibMarco(170,70,620,404); dibLetrero(206,88,32,"MODS",0x40c8ff);
    static const char* T[2][F_N]={{"Velocidad de la mira","Ayuda de punter\xc3\xad" "a","Giro de la consola","Contador de fps","Letra","Ir a la escena"},{"Aim speed","Aim assist","Gyro aim","FPS counter","Font","Go to scene"}}; static const char* SN[2][2]={{"no","s\xc3\xad"},{"off","on"}}; static const char* G[2][4]={{"apagado","suave","medio","fuerte"},{"off","low","medium","high"}};
    for(int i=0;i<F_N;i++){ std::string v; switch(i){ case F_PUNT: v=std::to_string(mods.puntero+1); break; case F_AYUDA: v=SN[ingles][mods.ayuda]; break; case F_GIRO: v=G[ingles][mods.giro]; break; case F_FPS: v=SN[ingles][mods.fps]; break; case F_LETRA: v=mods.letra?letras[mods.letra-1].nombre:"Original"; break; default: { char b[90]; snprintf(b,90,"%d %s",escena,M.ccn.nombreCuadro(escena).c_str()); v=b; } }
        uint32_t c=i==fila?0x40c8ff:0xe8e8e8; int y=148+i*42; if(i==fila){ dibCaja(192,(float)y-7,576,36,0xffe8c050); dibCaja(194,(float)y-5,572,32,0xff28587c); } dibLetrero(210,(float)y,22,T[ingles][i],c); dibLetrero(480,(float)y,22,("< "+v+" >").c_str(),c); }
    dibLetrero(210,430,18,ingles?"Left/Right: change   Cross: accept   Circle: close":"Izq./Der.: cambiar   Equis: aceptar   C\xc3\xadrculo: cerrar",0xb0b0b0); }
