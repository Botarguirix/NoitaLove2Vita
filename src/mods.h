#pragma once
#include "motor.h"
struct Mods { int pantalla=0,suave=1,puntero=2,ayuda=1,giro=0,fps=0; }; extern Mods mods;
void modsInicia(); bool modsPaso(uint32_t pulsado); bool modsAbierto(); bool modsTraga(uint32_t botones); void modsDibuja(double fps,double ms);
void dibLetrero(float x,float y,int alto,const char* s,uint32_t bgr); void dibCaja(float x,float y,float w,float h,uint32_t argb); void dibMarco(float x,float y,float w,float h); void sonPausaTodo(bool p);
