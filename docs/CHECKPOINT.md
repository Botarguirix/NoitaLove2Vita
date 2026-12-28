# Punto de control — 28-12-2026

## Hecho
- Tutorial entero en PC y en Vita3K solo con botones de la Vita (`--piloto`). Menú del título comprobado en PC.
- Nivel 1: diálogos, huida del robot, caída y comienzo de la calle, sin fallos y con su canción (PC; en Vita3K hasta que empieza la canción).
- Textos, avisos y dibujos hablan de los botones de la Vita.
- Las 15 escenas aguantan 900 pasos en PC sin caerse.
- Música original con DUMB: las 24 canciones se abren, suenan y repiten; volumen, fundidos y paradas como en el juego.

## Falta comprobar
- Que la música suene igual de oído: solo se ha comprobado con números.
- La ampliación final a la pantalla en Vita3K: el monitor del PC estaba apagado y la ventana sale negra también en otros programas. Mirarla con el monitor encendido (`VEN=20 tools/vita3k.sh ...`).
- Pausa con guardado, táctil, panel trasero y giro.
- Memoria total, VRAM, audio y carga de núcleos: solo en la consola.

## Siguiente
1. Expresión 2:23 (aviso «sin hacer» en el nivel 4).
2. Escuchar la música y compararla con el original (`NL2_MUSICA=carpeta` saca todas a WAV).
3. Ayudas de puntería.
4. Niveles 1 a 6 con Xoda, Rilo y Almond, jefes, guardado y récords.
5. Consola, pidiendo permiso y turno antes.

Cómo probar: [TESTING](TESTING.md).
