# Noitu Love 2: Devolution — PS Vita

Motor propio para PS Vita que lee los archivos de una copia legal del juego (Steam). **No incluye nada del juego**: hacen falta `nl2.exe` y `nl2.wgm` originales.

Estado: en desarrollo. Ver [docs/ROADMAP.md](docs/ROADMAP.md).

- Compilar en PC (MSYS2 UCRT64): `cmake -G Ninja -B build/pc && ninja -C build/pc`
- Probar en PC: `bash tools/pc.sh prueba --pasos 1200 --fotos 0-1199/100`

Código: MIT ([LICENSE](LICENSE)). Letra: Share Tech Mono, licencia OFL ([vita/fuentes/OFL.txt](vita/fuentes/OFL.txt)). `src/stb_truetype.h`: dominio público / MIT.
