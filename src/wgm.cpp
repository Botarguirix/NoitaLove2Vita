// Musica del juego (nl2.wgm). De momento solo lleva la cuenta de que suena; falta el reproductor.
#include "motor.h"
#include "plat.h"
static int cancion=-1,vol=100; static bool suena=false; static uint32_t finEn=0;
void modAbre(const std::string&){} void modCarga(int n){ cancion=n; } void modToca(){ suena=cancion>=0; finEn=0; } void modPara(){ suena=false; } void modFunde(int ms){ if(suena) finEn=M.ms+ms; } void modVol(int v){ vol=v; } int modVolDe(){ return vol; }
bool modSuena(){ if(finEn&&M.ms>=finEn){ suena=false; finEn=0; } return suena; } void modMezcla(float*,int){} std::string modEstado(){ return "sin musica todavia"; }
