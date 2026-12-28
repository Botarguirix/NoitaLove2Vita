// Musica del juego: nl2.wgm trae 24 partituras de Impulse Tracker sin instrumentos y un banco comun (ins.pax) comprimido con LZO1X.
// Se arma cada cancion en memoria y la toca DUMB, la misma biblioteca que usaba el juego original.
// El original la tocaba a 22050 Hz; aqui a 24000, la mitad justa de lo que pide la Vita, y se intercala una muestra de cada dos.
#include "motor.h"
#include "plat.h"
#include <algorithm>
#include <atomic>
#include <memory>
#include <mutex>
#include <dumb.h>
extern "C" int dumb_it_default_panning_separation;
typedef std::shared_ptr<DUH> DuhP; struct Hueco { int uni=-1; DuhP d; }; struct Trozo { size_t pos=0,comp=0,tam=0; };
static Bytes w; static std::vector<Trozo> uni,banco; static std::unordered_map<int,Hueco> hueco; static DuhP pista; static int pistaN=-1; static DUH_SIGRENDERER* sr=nullptr; static bool repite=true; static plat::Cerrojo mm;
static std::atomic<int> vol{100}; static std::atomic<bool> suena{false}; static int64_t fTot=0,fVa=0; static float gAnt=0,ult[2]={0,0}; static double tMus=0,tPeor=0; static int nMus=0;
static bool lzo(const uint8_t* s,size_t n,Bytes& o,size_t tam){ o.resize(tam); size_t i=0,p=0; int st=0; uint32_t t; const size_t fin=n;
    auto lit=[&](size_t l){ if(i+l>fin||p+l>tam) return false; memcpy(&o[p],s+i,l); i+=l; p+=l; return true; }; auto cop=[&](size_t d,size_t l){ if(d>p||p+l>tam) return false; uint8_t* a=&o[p]; const uint8_t* b=a-d; for(size_t k=0;k<l;k++) a[k]=b[k]; p+=l; return true; };
    auto largo=[&](uint32_t base,size_t& l){ l=0; while(i<fin&&!s[i]){ l+=255; i++; } if(i>=fin) return false; l+=base+s[i++]; return true; };
    if(!n) return false; if(s[0]>17){ size_t l=s[i++]-17; if(!lit(l)) return false; st=l<4?(int)l:4; }
    for(;;){ if(i>=fin) return false; t=s[i++]; size_t l,d; uint32_t e;
        if(t<16){ if(!st){ l=t; if(!t&&!largo(15,l)) return false; if(!lit(l+3)) return false; st=4; continue; } if(i>=fin) return false; uint32_t h=s[i++]; if(!(st==4?cop(2049+(h<<2)+(t>>2),3):cop((h<<2)+(t>>2)+1,2))) return false; e=t&3; }
        else if(t>=64){ if(i>=fin) return false; uint32_t h=s[i++]; if(!cop((h<<3)+((t>>2)&7)+1,(t>>5)+1)) return false; e=t&3; }
        else { uint32_t m=t>=32?31:7; l=t&m; if(!l&&!largo(m,l)) return false; if(i+2>fin) return false; uint32_t v=s[i]|s[i+1]<<8; i+=2; if(t>=32) d=(v>>2)+1; else { d=((t&8)<<11)+(v>>2); if(!d) return p==tam; d+=0x4000; } if(!cop(d,l+2)) return false; e=v&3; }
        if(!lit(e)) return false; st=(int)e; } }
static size_t busca(const char* q,size_t n,size_t a){ auto i=std::search(w.begin()+std::min(a,w.size()),w.end(),q,q+n); return i==w.end()?w.size():(size_t)(i-w.begin()); }
void modAbre(const std::string& ruta){ dumb_resampling_quality=DUMB_RQ_CUBIC; dumb_it_max_to_mix=64; FILE* f=fopen(ruta.c_str(),"rb"); if(!f){ plat::registro("[musica] no encuentro nl2.wgm\n"); return; } fseek(f,0,SEEK_END); w.resize((size_t)ftell(f)); fseek(f,0,SEEK_SET); if(fread(w.data(),1,w.size(),f)!=w.size()) w.clear(); fclose(f);
    size_t b=busca("WSP1",4,0); for(size_t a=0;(a=busca("WSF1",4,a))<b;a+=4){ size_t q=busca(".IT\0",4,a); if(q+13>b) break; Trozo t; t.tam=rU32(&w[q+5]); t.comp=rU32(&w[q+9]); t.pos=q+13; if(t.pos+t.comp+12>b) break; uni.push_back(t); }
    // Banco: cada instrumento es tamano, 30 bytes sin uso, comprimido, datos, ficha de 32 bytes y una marca por cada numero saltado, acabadas en cero
    if(b+13<w.size()){ size_t x=b+13; while(x+38<w.size()){ Trozo t; t.tam=rU32(&w[x]); t.comp=rU32(&w[x+34]); t.pos=x+38; if(t.comp>w.size()||t.pos+t.comp+32>w.size()||t.tam>8u<<20) break; banco.push_back(t); x=t.pos+t.comp+32; while(x<w.size()&&w[x]){ banco.push_back({}); x++; } x++; } }
    plat::registro("[musica] %d canciones y %d instrumentos\n",(int)uni.size(),(int)banco.size()); }
static bool arma(int n,Bytes& o){ if(n<0||n>=(int)uni.size()) return false; const Trozo& u=uni[n]; Bytes m,i; if(!lzo(&w[u.pos],u.comp,m,u.tam)) return false; size_t t=u.pos+u.comp,p=0; uint32_t c=rU32(&w[t]); if(c>256||t+12+c*18>w.size()) return false; size_t total=m.size(); for(uint32_t k=0;k<c;k++) total+=rU32(&w[t+16+k*18]); if(total>16u<<20) return false; o.clear(); o.reserve(total);
    for(uint32_t k=0;k<c;k++){ const uint8_t* q=&w[t+12+k*18]; uint32_t id=rU32(q),tam=rU32(q+4),des=rU32(q+8); if((tam&&(id>=banco.size()||banco[id].tam!=tam))||des<o.size()||p+(des-o.size())>m.size()) return false; size_t h=des-o.size(); o.insert(o.end(),m.begin()+p,m.begin()+p+h); p+=h; if(!tam) continue; if(!lzo(&w[banco[id].pos],banco[id].comp,i,tam)) return false; o.insert(o.end(),i.begin(),i.end()); } o.insert(o.end(),m.begin()+p,m.end()); return true; }
static DuhP abre(int n){ for(auto& h:hueco) if(h.second.uni==n&&h.second.d) return h.second.d; if(pistaN==n&&pista) return pista; double t0=plat::segundos(); Bytes o; if(!arma(n,o)){ plat::registro("[musica] la cancion %d no se deja abrir\n",n); return nullptr; } double t1=plat::segundos(); DUMBFILE* f=dumbfile_open_memory((const char*)o.data(),o.size()); DUH* d=f?dumb_read_it_quick(f):nullptr; if(f) dumbfile_close(f); if(!d){ plat::registro("[musica] DUMB no acepta la cancion %d\n",n); return nullptr; }
    plat::registro("[musica] cancion %d lista: %.1f MiB en %.0f + %.0f ms\n",n,o.size()/1048576.,(t1-t0)*1000,(plat::segundos()-t1)*1000); return DuhP(d,unload_duh); }
void modCarga(int n,int h){ DuhP d=abre(n); hueco[h]={n,d}; }
static void corta(){ if(sr) duh_end_sigrenderer(sr); sr=nullptr; suena=false; fTot=0; }
void modPista(int h){ auto i=hueco.find(h); DuhP viejo; std::lock_guard<plat::Cerrojo> q(mm); corta(); viejo=pista; if(i!=hueco.end()){ pista=i->second.d; pistaN=i->second.uni; } else { pista=nullptr; pistaN=-1; } }
// Al volver al principio DUMB pregunta: 0 = sigue
static int sigue(void*){ return 0; }
static void bucle(){ if(!sr) return; if(DUMB_IT_SIGRENDERER* it=duh_get_it_sigrenderer(sr)){ dumb_it_set_loop_callback(it,repite?sigue:dumb_it_callback_terminate,nullptr); dumb_it_set_xm_speed_zero_callback(it,repite?nullptr:dumb_it_callback_terminate,nullptr); dumb_it_set_resampling_quality(it,DUMB_RQ_CUBIC); } }
void modToca(){ std::lock_guard<plat::Cerrojo> q(mm); corta(); if(!pista) return; sr=duh_start_sigrenderer(pista.get(),0,2,0); bucle(); gAnt=vol/100.f; ult[0]=ult[1]=0; suena=sr!=nullptr; plat::registro("[musica] suena la %d\n",pistaN); }
void modPara(){ std::lock_guard<plat::Cerrojo> q(mm); corta(); } void modFunde(int ms){ std::lock_guard<plat::Cerrojo> q(mm); if(sr){ fTot=std::max<int64_t>(1,(int64_t)ms*48); fVa=0; } } void modRepite(bool r){ std::lock_guard<plat::Cerrojo> q(mm); repite=r; bucle(); }
void modVol(int v){ vol=std::max(0,v); } int modVolDe(){ return vol; } bool modSuena(){ return suena; }
void modMezcla(float* z,int n,float aj){ std::lock_guard<plat::Cerrojo> q(mm); if(!sr) return; double t0=plat::segundos(); static sample_t** b=nullptr; static int cab=0; const int nt=n; n/=2; if(n>cab){ if(b) destroy_sample_buffer(b); b=allocate_sample_buffer(2,n); cab=b?n:0; } if(!b) return; dumb_silence(b[0],2L*n);
    long k=0; for(int v=0;v<4&&k<n;v++){ sample_t* q[1]={b[0]+k*2}; long m=duh_sigrenderer_generate_samples(sr,1.f,65536.f/24000.f,n-k,q); k+=m; if(!repite||(!m&&v)) break; }   // al dar la vuelta entrega un trozo corto: se pide el resto
    float g=vol/100.f; if(fTot) g*=std::max(0.f,1.f-(float)(fVa+nt)/fTot); const float e=1/8388608.f; float a=gAnt*e,da=(g-gAnt)*e/n; auto top=[](float x){ return x>1?1.f:x<-1?-1.f:x; };   // el original recorta la musica aparte de los efectos
    const sample_t* s=b[0]; for(long i=0;i<k;i++,a+=da){ float x=top(s[i*2]*a)*aj,y=top(s[i*2+1]*a)*aj; float* q=z+i*4; q[0]+=(ult[0]+x)*.5f; q[1]+=(ult[1]+y)*.5f; q[2]+=x; q[3]+=y; ult[0]=x; ult[1]=y; }
    gAnt=g; if(fTot) fVa+=nt; if(k<n||(fTot&&fVa>=fTot)) corta(); double t=plat::segundos()-t0; tMus+=t; tPeor=std::max(tPeor,t); nMus++; }
std::string modEstado(){ std::lock_guard<plat::Cerrojo> q(mm); char b[160]; snprintf(b,160,"musica %d%s vol %d, %.2f ms por mezcla (peor %.2f)",pistaN,sr?"":" parada",(int)vol,nMus?tMus*1000/nMus:0.,tPeor*1000); tMus=tPeor=0; nMus=0; return b; }
// Prueba: todas las canciones a WAV, para escucharlas y compararlas (NL2_MUSICA=carpeta)
void modPrueba(const std::string& dir,int seg){ const char* so=getenv("NL2_SOLO"); for(int n=0;n<(int)uni.size();n++){ if(so&&!strstr(so,(","+std::to_string(n)+",").c_str())) continue; modCarga(n,0); modPista(0); modVol(100); modToca(); std::vector<int16_t> o; std::vector<float> z(2048); double cuadra=0; float pico=0; double t0=plat::segundos(); for(int i=0;i<seg*48000/1024&&modSuena();i++){ std::fill(z.begin(),z.end(),0.f); modMezcla(z.data(),1024,1); for(float x:z){ pico=std::max(pico,fabsf(x)); cuadra+=x*x; o.push_back((int16_t)std::max(-32768.f,std::min(32767.f,x*32767))); } }
        double t=plat::segundos()-t0; plat::registro("[musica] prueba %d: %.1f s, pico %.2f, media %.3f, %.2f ms por 1024 | %s\n",n,o.size()/96000.,pico,o.empty()?0.:sqrt(cuadra/o.size()),o.empty()?0.:t*1000/(o.size()/2048.),modEstado().c_str()); char r[32]; snprintf(r,32,"/%02d.wav",n); if(FILE* f=dir=="no"?nullptr:fopen((dir+r).c_str(),"wb")){ uint32_t c[11]={0x46464952,(uint32_t)(36+o.size()*2),0x45564157,0x20746d66,16,0x20001,48000,192000,0x100004,0x61746164,(uint32_t)(o.size()*2)}; fwrite(c,4,11,f); fwrite(o.data(),2,o.size(),f); fclose(f); } } }
