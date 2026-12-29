# Pruebas

- PC: `tools/pc.sh nombre [opciones]`. Fotos en `work/fotos/nombre.png`.
- Vita3K propio: `tools/vita3k.sh nombre SEGUNDOS "opciones"`. Usa la versión 4731 con OpenGL; la 4170 no deja leer la imagen.
- **Consola:** `tools/vita.sh nombre SEGUNDOS "opciones"`, con permiso y turno. Usa `tools/va.sh` (vita-agent) y `tools/local.env`, que no va a git. Deja registro, medidas y dos fotos en `work/fotos/vita/`. Hay que instalar antes el VPK de pruebas.
- Tutorial entero solo con botones de Vita: `--escena 2 --pasos 5000 --piloto`. Bien si llega a la lección 3000 y vuelve a la escena 1.
- Menú: `--guion 100:x:4,400:x:4,560:aba:4,590:aba:4`.
- Textos y dibujos: `NL2_IMAGENES=work/imagenes.bin` vuelca imágenes y escribe todos los textos con `[texto]`.
- Música: `NL2_MUSICA=work/musica` guarda 60 s de cada canción en WAV; `NL2_SOLO=,2,5,` elige cuáles. Detalles en [MUSICA](MUSICA.md).
- Nivel 1 hasta la calle: `--escena 4 --pasos 2600`, ✕ cada 60 pasos del 200 al 500 y `620:der:1900`.
- **Niveles con jugador automático:** `N=16 T=400 bash tools/niveles.sh ETIQUETA PASOS "4 5 6" --empuja 400 --glob 22=2,24=0`. Escenas: 4 a 9 son los niveles 1 a 6, 10 el final, 11 nivel superado, 12 Game Over, 13 final y créditos, 14 Records.
  - `--glob`: 9 nivel (0 a 6), 17 dificultad, 19 continuaciones, 22 punto de control (el nivel 1 solo tiene 0 y 1), 24 personaje (0 Xoda, 1 Rilo, 3 Almond).
  - `--empuja N`: tras N pasos sin avanzar lo lleva por el camino libre y ayuda contra los jefes; lo anota.
  - `NL2_META=5670,1290,6000,1300`: metas a mano; hacen falta en la bajada del nivel 6 (punto 2). `NL2_MAPA=1` dibuja los huecos en el registro.
  - `NL2_AYUDA=700`: ayuda contra el jefe cada 700 pasos aunque ya le haga daño (jefes con cuenta atrás de Rilo).
  - `NL2_PON=paso,x,y` coloca al personaje; `NL2_TRAZA=desde-hasta` anota su posición en cada paso.
  - En Vita3K las variables van con `--entorno NOMBRE=valor`.
- Táctil, panel trasero, stick y giro: `--mando 600:toque:480:180:5,700:atras:4:0,800:giro:-1000:500:60 --mods 2,1` (giro, ayuda). `NL2_OPCIONES=1` anota dónde está la mira y las opciones en cada foto.
- `NL2_CARGA=foto.bmp` guarda la pantalla de carga (o la de error con `NL2_DATOS` mal) y `PR_TODO=1` mete el menú MODS en las fotos. La letra se elige con `font=N` en `partidas/mods.ini`.
- `EXE=ruta`: usar otra copia del programa mientras se compila.
- `--diag`: prueba el dibujo por partes.

## Trampas
- En Vita3K las fotos son del lienzo del juego (320×240). La ampliación final a la pantalla no se puede leer allí: hay que mirarla en la ventana, con el monitor encendido.
- Las cifras de VRAM de Vita3K no valen (salen negativas).
- Si Vita3K se cierra al arrancar, su caché de sombreadores puede estar dañada (`cache/shaders/NOIT0000x`).
- Al tocar `src/vita_textos.cpp`, cambiar `MARCA` en `src/img.cpp` para rehacer la caché de imágenes.
- vita-agent no vuelve a copiar un archivo idéntico a otro ya enviado: por eso `vita.sh` añade relleno a `prueba.txt`.
- vita-agent manda L y R por la lectura ampliada del mando (`sceCtrlPeekBufferPositiveExt2`), no por la normal. El juego lee las dos.
- Los tirones de 50 a 120 ms con el jugador automático son suyos: calcula el camino (`[camino] … para el juego N ms`).
- Compilar para Vita tarda de 1 a 3 minutos: siempre en segundo plano.
