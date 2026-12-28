# Pruebas

- PC: `tools/pc.sh nombre [opciones]`. Fotos en `work/fotos/nombre.png`.
- Vita3K propio: `tools/vita3k.sh nombre SEGUNDOS "opciones"`. Usa la versión 4731 con OpenGL; la 4170 no deja leer la imagen.
- Tutorial entero solo con botones de Vita: `--escena 2 --pasos 5000 --piloto`. Bien si llega a la lección 3000 y vuelve a la escena 1.
- Menú: `--guion 100:x:4,400:x:4,560:aba:4,590:aba:4`.
- Textos y dibujos: `NL2_IMAGENES=work/imagenes.bin` vuelca imágenes y escribe todos los textos con `[texto]`.
- Música: `NL2_MUSICA=work/musica` guarda 60 s de cada canción en WAV; `NL2_SOLO=,2,5,` elige cuáles. Detalles en [MUSICA](MUSICA.md).
- Nivel 1 hasta la calle: `--escena 4 --pasos 2600`, ✕ cada 60 pasos del 200 al 500 y `620:der:1900`.
- `--diag`: prueba el dibujo por partes.

## Trampas
- En Vita3K las fotos son del lienzo del juego (320×240). La ampliación final a la pantalla no se puede leer allí: hay que mirarla en la ventana, con el monitor encendido.
- Las cifras de VRAM de Vita3K no valen (salen negativas).
- Si Vita3K se cierra al arrancar, su caché de sombreadores puede estar dañada (`cache/shaders/NOIT0000x`).
- Al tocar `src/vita_textos.cpp`, cambiar `MARCA` en `src/img.cpp` para rehacer la caché de imágenes.
- Compilar para Vita tarda de 1 a 3 minutos: siempre en segundo plano.
