#include "ccn.h"
#include "plat.h"
#include <zlib.h>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#ifdef __vita__
#include <psp2/io/fcntl.h>
#endif
static std::string bajo(std::string s){ for(auto& c:s) if(c>='A'&&c<='Z') c+=32; return s; }
std::string utf8(const U16& s){ std::string r; for(size_t i=0;i<s.size();i++){ uint32_t c=s[i]; if(c>=0xd800&&c<0xdc00&&i+1<s.size()) c=0x10000+((c-0xd800)<<10)+(s[++i]-0xdc00);
    if(c<0x80) r+=(char)c; else if(c<0x800){ r+=(char)(0xc0|c>>6); r+=(char)(0x80|(c&63)); } else if(c<0x10000){ r+=(char)(0xe0|c>>12); r+=(char)(0x80|(c>>6&63)); r+=(char)(0x80|(c&63)); } else { r+=(char)(0xf0|c>>18); r+=(char)(0x80|(c>>12&63)); r+=(char)(0x80|(c>>6&63)); r+=(char)(0x80|(c&63)); } } return r; }
U16 u16(const std::string& s){ U16 r; for(size_t i=0;i<s.size();){ uint8_t c=s[i++]; uint32_t v=c; int n=0; if(c>=0xf0){ v=c&7; n=3; } else if(c>=0xe0){ v=c&15; n=2; } else if(c>=0xc0){ v=c&31; n=1; } while(n--&&i<s.size()) v=v<<6|((uint8_t)s[i++]&63);
    if(v>=0x10000){ v-=0x10000; r+=(char16_t)(0xd800+(v>>10)); r+=(char16_t)(0xdc00+(v&1023)); } else r+=(char16_t)v; } return r; }
static const uint16_t W1252[32]={0x20ac,0x81,0x201a,0x192,0x201e,0x2026,0x2020,0x2021,0x2c6,0x2030,0x160,0x2039,0x152,0x8d,0x17d,0x8f,0x90,0x2018,0x2019,0x201c,0x201d,0x2022,0x2013,0x2014,0x2dc,0x2122,0x161,0x203a,0x153,0x9d,0x17e,0x178};
U16 cad(const uint8_t* p,size_t max){ U16 r; for(size_t i=0;i<max&&p[i];i++) r+=(char16_t)(p[i]>=128&&p[i]<160?W1252[p[i]-128]:p[i]); return r; }

// Lectura con posicion: en la Vita, sceIo directo (fread va a pasos pequenos y no es de fiar entre hilos)
bool CCN::lee(uint32_t off,void* d,uint32_t n){
#ifdef __vita__
    static plat::Cerrojo c; c.lock(); bool r=sceIoPread((SceUID)(intptr_t)f-1,d,n,off)==(int)n; c.unlock(); return r;   // Vita3K mueve el puntero del archivo: dos hilos a la vez leian basura
#else
    static plat::Cerrojo c; c.lock(); bool r=!fseek((FILE*)f,(long)off,SEEK_SET)&&fread(d,1,n,(FILE*)f)==n; c.unlock(); return r;
#endif
}
std::vector<CCN::Bloque> CCN::lista(uint32_t q,uint32_t fin,bool uno){ std::vector<Bloque> L; uint8_t h[8];
    while(q+8<=fin&&lee(q,h,8)){ Bloque b{rU16(h),rU16(h+2),q+8,rU32(h+4)}; if(b.tam>fin-q-8) break; L.push_back(b); q+=8+b.tam; if(b.id==0x7f7f||uno) break; } return L; }
static Bytes infla(const uint8_t* p,uint32_t n,uint32_t tam){ if(tam>64u<<20){ plat::registro("[datos] bloque con tamano imposible (%u)\n",tam); return Bytes(); } Bytes r(tam); uLongf z=tam; if(tam&&uncompress(r.data(),&z,p,n)!=Z_OK){ plat::registro("[datos] bloque comprimido con error\n"); r.resize(z<tam?z:tam); } return r; }
Bytes CCN::datos(const Bloque& b){ Bytes d(b.tam); if(b.tam&&!lee(b.off,d.data(),b.tam)){ d.clear(); return d; }
    if(b.fl==1) return b.tam<8?Bytes():infla(d.data()+8,b.tam-8,rU32(&d[0]));
    return d; }
static Anim* leeAnim(const uint8_t* p,const uint8_t* fin){ auto* a=new Anim; for(int d=0;d<32;d++){ int o=rU16(p+2*d); if(!o) continue; const uint8_t* q=p+o; if(q+8>fin) continue; AnimDir& D=a->dir[d]; D.minV=q[0]; D.maxV=q[1]; D.repite=rU16(q+2); D.vuelta=rU16(q+4); int n=rU16(q+6); for(int i=0;i<n&&q+10+2*i<=fin;i++) D.img.push_back(rU16(q+8+2*i)); a->tiene|=1u<<d; }
    for(int d=0;d<32;d++){ a->tri[d]=a->anti[d]=(uint8_t)d; if(a->tiene>>d&1||!a->tiene) continue; int i=1,j=1; while(!(a->tiene>>((d+i)&31)&1)) i++; while(!(a->tiene>>((d-j)&31)&1)) j++; a->tri[d]=(uint8_t)((d+i)&31); a->anti[d]=(uint8_t)((d-j)&31); if(a->tri[d]==a->anti[d]||i<j) a->tri[d]|=0x40; else if(j<i) a->anti[d]|=0x40; }
    return a; }
void CCN::objeto(const std::vector<Bloque>& L){ auto* o=new InfoObj; for(int i=0;i<8;i++) o->cual[i]=-1;
    for(auto& b:L){ if(b.id==0x4444){ Bytes h=datos(b); if(h.size()<16) continue; o->handle=rU16(&h[0]); o->tipo=rS16(&h[2]); o->flags=rU16(&h[4]); o->tinta=rU32(&h[8]); o->tintaP=rU32(&h[12]); }
        else if(b.id==0x4445){ Bytes h=datos(b); o->nombre=utf8(cad(h.data(),h.size())); } else if(b.id==0x4446) o->prop=datos(b); else if(b.id==0x4448) o->fx=datos(b); }
    Bytes& p=o->prop; const uint8_t* fin=p.data()+p.size();
    if(o->tipo<2){ if(p.size()>=18){ o->obst=rU16(&p[4]); o->colis=rU16(&p[6]); o->ancho=rS32(&p[8]); o->alto=rS32(&p[12]); if(o->tipo==1) o->imagen=rU16(&p[16]); else if(p.size()>=28){ o->forma=rU16(&p[22]); o->relleno=rU16(&p[24]); if(o->relleno==3) o->imagen=rU16(&p[26]); } } }
    else if(p.size()>=62){ o->oe=rU32(&p[16]); for(int i=0;i<8;i++) o->cual[i]=rS16(&p[20+2*i]); o->flags2=rU16(&p[42]); o->pref=rU16(&p[44]); o->pCnt=rU16(&p[10]); o->pSis=rU16(&p[12]); o->pExt=rU16(&p[36]);   // en esta version, movimientos y animaciones van al reves que en la 284
        int a=rU16(&p[6]); if(o->tipo==2&&a){ const uint8_t* q=&p[a]; int n=rU16(q+2); o->anim.assign(n,nullptr); for(int i=0;i<n;i++) if(int x=rU16(q+4+2*i)) o->anim[i]=leeAnim(q+x,fin);
            static const int8_t sus[12][3]={{3,1,2},{2,0,-1},{1,0,-1},{0,1,2},{0,-1,-1},{0,1,2},{0,1,2},{1,2,0},{0,1,2},{1,2,0},{0,1,2},{0,1,2}};
            int prim=0; while(prim<n&&!o->anim[prim]) prim++; o->animDe.resize(n); for(int i=0;i<n;i++){ int r=i; if(!o->anim[i]){ r=-1; if(i<12) for(int k:sus[i]) if(k>=0&&k<n&&o->anim[k]){ r=k; break; } if(r<0) r=prim<n?prim:0; } o->animDe[i]=(int16_t)r; } }
        if(int m=rU16(&p[4])) if(rU32(&p[m])){ int q=m+rS32(&p[m+4+8]); if(q+12<=(int)p.size()){ o->dirIni=rU32(&p[q+8]); o->mov.tipo=rS16(&p[q+2]); o->mov.anda=p[q+4]; if(o->mov.tipo==4&&q+22<=(int)p.size()){ o->mov.vel=rS16(&p[q+12]); o->mov.dec=rS16(&p[q+20]); } } }
        if(int v=rU16(&p[38])){ int n=rU16(&p[v]); for(int i=0;i<n;i++) o->val.push_back(rS32(&p[v+2+4*i])); o->valFlags=rU32(&p[v+2+4*n]); }
        if(int v=rU16(&p[40])){ int n=rU16(&p[v]); const uint8_t* q=&p[v+2]; for(int i=0;i<n&&q<fin;i++){ o->str.push_back(cad(q,fin-q)); q+=o->str.back().size()+1; } } }
    if((int)oi.size()<=o->handle) oi.resize(o->handle+1); oi[o->handle]=o; }
bool CCN::medidas(uint32_t off){ uint8_t h[16]; if(!lee(off,h,4)) return false; int n=rS32(h);
    if(!cacheMedidas.empty()) if(FILE* c=fopen(cacheMedidas.c_str(),"rb")){ uint32_t z[4]; bool ok=fread(z,4,4,c)==4&&z[0]==0x4d504802&&z[1]==tamArch&&z[2]<70000; if(ok){ med.resize(z[2]); ok=fread(med.data(),sizeof(Medida),z[2],c)==z[2]; } fclose(c); if(ok) return true; med.clear(); }
    // Las cabeceras van seguidas en el archivo: se lee por bloques grandes en vez de saltar 8587 veces
    const uint32_t B=1<<20; Bytes buf(B+4096); uint32_t ini=0,hay=0,q=off+4; auto en=[&](uint32_t p,uint32_t m)->const uint8_t*{ if(p<ini||p+m>ini+hay){ ini=p; hay=tamArch-p<B?tamArch-p:B; if(!lee(p,buf.data(),hay)) return nullptr; } return p+m<=ini+hay?&buf[p-ini]:nullptr; };
    for(int i=0;i<n;i++){ const uint8_t* c=en(q,12); if(!c) return false; int hd=rS32(c); uint32_t comp=rU32(c+8); uint8_t d[64]; uint32_t m=comp<256?comp:256; c=en(q+12,m); if(!c) return false;
        z_stream z{}; z.next_in=(Bytef*)c; z.avail_in=m; z.next_out=d; z.avail_out=sizeof d; inflateInit(&z); int r=inflate(&z,Z_SYNC_FLUSH); inflateEnd(&z); if((r!=Z_OK&&r!=Z_STREAM_END&&r!=Z_BUF_ERROR)||z.total_out<32) return false;
        if(hd>=(int)med.size()) med.resize(hd+1); Medida& M=med[hd]; M.w=rU16(d+12); M.h=rU16(d+14); M.alfa=d[17]; M.hx=rS16(d+20); M.hy=rS16(d+22); M.ax=rS16(d+24); M.ay=rS16(d+26); M.off=q; M.comp=comp; q+=12+comp; }
    if(!cacheMedidas.empty()) if(FILE* c=fopen(cacheMedidas.c_str(),"wb")){ uint32_t z[4]={0x4d504802,tamArch,(uint32_t)med.size(),0}; fwrite(z,4,4,c); fwrite(med.data(),sizeof(Medida),med.size(),c); fclose(c); }
    return true; }
bool CCN::abrir(const char* ruta){
#ifdef __vita__
    SceUID h=sceIoOpen(ruta,SCE_O_RDONLY,0); if(h<0) return false; f=(void*)(intptr_t)(h+1); tamArch=(uint32_t)sceIoLseek(h,0,SCE_SEEK_END);
#else
    f=fopen(ruta,"rb"); if(!f) return false; fseek((FILE*)f,0,SEEK_END); tamArch=(uint32_t)ftell((FILE*)f);
#endif
    uint32_t ini=0; { const uint32_t B=1<<20; Bytes b(B); for(uint32_t q=0;q+16<tamArch&&!ini;q+=B-16){ uint32_t n=tamArch-q<B?tamArch-q:B; if(!lee(q,b.data(),n)) break; for(uint32_t i=0;i+6<n;i++) if(!memcmp(&b[i],"PAME\x02\x03",6)){ ini=q+i; break; } } }
    if(!ini){ plat::registro("[datos] nl2.exe no es el esperado (no aparece la cabecera de Fusion)\n"); return false; }
    std::vector<Bloque> L=lista(ini+16,tamArch); auto busca=[&](int id)->Bloque*{ for(auto& b:L) if(b.id==id) return &b; return nullptr; }; if(auto* b=busca(0x2224)){ Bytes nm=datos(*b); nombre=utf8(cad(nm.data(),nm.size())); }
    for(auto& b:L) if(b.id==0x3333) frames.push_back(b); nCuadros=(int)frames.size();
    if(auto* b=busca(0x222b)){ Bytes d=datos(*b); for(size_t i=0;i+1<d.size();i+=2) orden.push_back(rU16(&d[i])); }
    if(auto* b=busca(0x2229)){ Bytes d; uint8_t c[4]; lee(b->off,c,4); int n=rS32(c); uint32_t q=b->off+4; for(int i=0;i<n;i++){ auto O=lista(q,b->off+b->tam); if(O.empty()) break; q=O.back().off+O.back().tam; objeto(O); } }
    if(auto* b=busca(0x2232)){ Bytes d=datos(*b); int n=d.size()>=2?rU16(&d[0]):0; for(int i=0;i<n&&2+4*i+4<=(int)d.size();i++) glob.push_back(rS32(&d[2+4*i])); }
    if(auto* b=busca(0x6667)){ uint8_t c[12]; lee(b->off,c,4); int n=rS32(c); uint32_t q=b->off+4; for(int i=0;i<n;i++){ lee(q,c,12); Bytes z(rU32(c+8)); lee(q+12,z.data(),(uint32_t)z.size()); Bytes d=infla(z.data(),(uint32_t)z.size(),rU32(c+4)); int h=rS32(c)-1; if(h<0) h=0; if((int)fuentes.size()<=h) fuentes.resize(h+1); if(d.size()>40){ Fuente& F=fuentes[h]; F.alto=rS32(&d[12]); F.peso=rS32(&d[28]); F.cursiva=d[32]; F.nombre=cad(&d[40],d.size()-40); } q+=12+rU32(c+8); } }
    if(auto* b=busca(0x6668)){ uint8_t c[32]; lee(b->off,c,4); int n=rS32(c); uint32_t q=b->off+4; for(int i=0;i<n;i++){ lee(q,c,28); q+=28; Son s; int hd=rS32(c)-1; s.tam=rU32(c+12); s.nl=rS32(c+24); if(rU32(c+16)&0x20) s.comp=0,s.off=q,q+=s.tam; else { uint8_t z[4]; lee(q,z,4); s.comp=rU32(z); s.off=q+4; q+=4+s.comp; }
        uint32_t m=s.comp?(s.comp<512?s.comp:512):(uint32_t)s.nl; Bytes t(m); lee(s.off,t.data(),m); if(s.comp){ Bytes d(s.nl); z_stream y{}; y.next_in=t.data(); y.avail_in=m; y.next_out=d.data(); y.avail_out=(uInt)d.size(); inflateInit(&y); inflate(&y,Z_SYNC_FLUSH); inflateEnd(&y); t=d; } s.nombre=utf8(cad(t.data(),t.size())); if(hd<0) hd=0; if((int)son.size()<=hd) son.resize(hd+1); sonNom[bajo(s.nombre)]=hd; son[hd]=s; } }
    auto* b=busca(0x6666); if(!b||!medidas(b->off)){ plat::registro("[datos] banco de imagenes ilegible\n"); return false; }
    return !frames.empty(); }
std::string CCN::nombreCuadro(int n){ static std::vector<std::string> N; if(N.empty()) for(auto& F:frames){ std::string r; for(auto& b:lista(F.off,F.off+F.tam)) if(b.id==0x3335){ Bytes d=datos(b); r=utf8(cad(d.data(),d.size())); break; } N.push_back(r); } return n>=0&&n<(int)N.size()?N[n]:""; }
bool CCN::cuadro(int n,Cuadro& c){ int fr=n; if(fr<0) return false; if(fr>=(int)frames.size()) return false; c=Cuadro(); auto& F=frames[fr];
    for(auto& b:lista(F.off,F.off+F.tam)){ if(b.id==0x7f7f) break; if(b.id!=0x3334&&b.id!=0x3335&&b.id!=0x3338&&b.id!=0x3341&&b.id!=0x3342&&b.id!=0x333c&&b.id!=0x333d) continue; Bytes d=datos(b);
        if(b.id==0x3334&&d.size()>=16){ c.w=rS32(&d[0]); c.h=rS32(&d[4]); c.fondo=rU32(&d[8]); c.flags=rU32(&d[12]); }
        else if(b.id==0x333c&&d.size()>=20){ c.entra.ms=rS32(&d[8]); c.entra.color=rU32(&d[16]); }
        else if(b.id==0x3335) c.nombre=utf8(cad(d.data(),d.size()));
        else if(b.id==0x3342&&d.size()>=16){ c.vx1=rS32(&d[0]); c.vy1=rS32(&d[4]); c.vx2=rS32(&d[8]); c.vy2=rS32(&d[12]); }
        else if(b.id==0x3341&&d.size()>4){ int m=rS32(&d[0]); size_t q=4; for(int i=0;i<m&&q+20<=d.size();i++){ Capa k; k.flags=rU32(&d[q]); k.cx=rF32(&d[q+4]); k.cy=rF32(&d[q+8]); k.nFondo=rS32(&d[q+12]); k.primero=rS32(&d[q+16]); q+=20; U16 s=cad(&d[q],d.size()-q); q+=s.size()+1; k.nombre=utf8(s); c.capas.push_back(k); } }
        else if(b.id==0x3338&&d.size()>=4){ int m=rS32(&d[0]); for(int i=0;i<m&&24+20*i<=(int)d.size();i++){ const uint8_t* p=&d[4+20*i]; c.inst.push_back({rU16(p),rU16(p+2),rS32(p+4),rS32(p+8),rS16(p+12),rS16(p+14),rS16(p+16)}); } }
        else if(b.id==0x333d) c.ev=std::move(d); }
    return true; }
bool CCN::imagen(int h,Imagen& im){ const Medida& M=medida(h); if(!M.comp) return false; Bytes z(M.comp); uint8_t c[12]; if(!lee(M.off,c,12)||!lee(M.off+12,z.data(),M.comp)) return false; Bytes d=infla(z.data(),M.comp,rU32(c+4)); if(d.size()<32) return false;
    im.w=rU16(&d[12]); im.h=rU16(&d[14]); im.gm=d[16]; im.fl=d[17]; im.hx=rS16(&d[20]); im.hy=rS16(&d[22]); im.ax=rS16(&d[24]); im.ay=rS16(&d[26]); im.transp=rU32(&d[28]);
    int w=im.w,hh=im.h; size_t fila=(size_t)((w+1)&~1)*3,filaA=(w+3)&~3; bool al=im.fl&16; if(im.gm!=4||d.size()<32+fila*hh+(al?filaA*hh:0)){ plat::registro("[datos] imagen %d con formato inesperado (%d, %x)\n",h,im.gm,im.fl); return false; }
    im.px.resize((size_t)w*hh*4); const uint8_t* s=&d[32]; const uint8_t* a=s+fila*hh; uint8_t tr=im.transp&255,tg=im.transp>>8&255,tb=im.transp>>16&255;
    for(int y=0;y<hh;y++){ const uint8_t* q=s+fila*y; const uint8_t* k=a+filaA*y; uint8_t* o=&im.px[(size_t)y*w*4]; if(al) for(int x=0;x<w;x++,q+=3,o+=4){ o[0]=q[2]; o[1]=q[1]; o[2]=q[0]; o[3]=k[x]; } else for(int x=0;x<w;x++,q+=3,o+=4){ o[0]=q[2]; o[1]=q[1]; o[2]=q[0]; o[3]=(q[2]==tr&&q[1]==tg&&q[0]==tb)?0:255; } }
    vitaImagen(h,im); return true; }
int CCN::sonidoPorNombre(const std::string& n) const { auto i=sonNom.find(bajo(n)); return i==sonNom.end()?-1:i->second; }
// ADPCM de Microsoft (un solo efecto lo usa)
static Bytes adpcm(const Bytes& e,int ch,int blo){ static const int C1[]={256,512,0,192,240,460,392},C2[]={0,-256,0,64,0,-208,-232},AD[]={230,230,230,230,307,409,512,614,768,614,512,409,307,230,230,230}; Bytes o; if(blo<7*ch||ch>2) return o; auto pon=[&](int v){ o.push_back((uint8_t)v); o.push_back((uint8_t)(v>>8)); };
    for(size_t q=0;q+7*ch<=e.size();q+=blo){ const uint8_t* p=&e[q]; const size_t n=std::min<size_t>(blo,e.size()-q); int a[2],b[2],d[2],s1[2],s2[2]; for(int c=0;c<ch;c++){ int k=std::min<int>(p[c],6); a[c]=C1[k]; b[c]=C2[k]; d[c]=rS16(p+ch+2*c); s1[c]=rS16(p+3*ch+2*c); s2[c]=rS16(p+5*ch+2*c); } for(int c=0;c<ch;c++) pon(s2[c]); for(int c=0;c<ch;c++) pon(s1[c]);
        int c=0; for(size_t i=7*ch;i<n;i++) for(int m=0;m<2;m++){ int v=m?p[i]&15:p[i]>>4,s=v>7?v-16:v,r=((s1[c]*a[c]+s2[c]*b[c])>>8)+s*d[c]; r=std::max(-32768,std::min(32767,r)); s2[c]=s1[c]; s1[c]=r; pon(r); d[c]=std::max(16,AD[v]*d[c]>>8); if(++c==ch) c=0; } }
    return o; }
bool CCN::sonido(int h,Sonido& s){ if(h<0||h>=(int)son.size()||!son[h].tam) return false; Son& S=son[h]; Bytes z(S.comp?S.comp:S.tam); if(!lee(S.off,z.data(),(uint32_t)z.size())) return false; if(S.comp) z=infla(z.data(),(uint32_t)z.size(),S.tam); size_t q=S.nl; if(z.size()<q+44||memcmp(&z[q],"RIFF",4)) return false;
    int fmt=1,blo=0; s.nombre=S.nombre; q+=12; while(q+8<=z.size()){ uint32_t n=rU32(&z[q+4]); if(!memcmp(&z[q],"fmt ",4)){ fmt=rU16(&z[q+8]); if(fmt!=1&&fmt!=2&&fmt!=0xfffe) return false; blo=rU16(&z[q+20]); s.canales=rU16(&z[q+10]); s.hz=rS32(&z[q+12]); s.bits=rU16(&z[q+22]); } else if(!memcmp(&z[q],"data",4)){ if(n>z.size()-q-8) n=(uint32_t)(z.size()-q-8); s.pcm.assign(&z[q+8],&z[q+8]+n); break; } q+=8+n+(n&1); }
    if(fmt==2&&s.canales){ s.pcm=adpcm(s.pcm,s.canales,blo); s.bits=16; }
    return s.canales&&!s.pcm.empty(); }
