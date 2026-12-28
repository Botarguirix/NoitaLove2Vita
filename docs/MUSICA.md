# Música (`nl2.wgm`)

- `WGM1`: 24 partituras `WSF1` de Impulse Tracker, sin instrumentos, comprimidas con LZO1X. Cada una dice qué instrumentos usa y en qué punto van (18 bytes por entrada: número, tamaño, destino).
- `WSP1`: banco común. Tiene 99 números, pero solo 41 instrumentos; los `>` tras una ficha son números saltados.
- `src/wgm.cpp` junta partitura e instrumentos en memoria y los toca con DUMB (`terceros/dumb`).
- El original usa DUMB a 22 050 Hz con interpolación cúbica; aquí, 24 000 Hz y se intercala hasta 48 000.
- **Cambios en DUMB** (marcados con «NoitaLove2Vita» en `terceros/dumb`): la mezcla cúbica va del instrumento a la salida en una sola pasada, de cuatro en cuatro muestras con NEON y sin tabla. El camino de siempre queda para rampas de volumen, instrumentos en estéreo y los bordes de los bucles.
- Comprobado en PC con las 24 canciones (60 s de cada una) contra la versión anterior: misma energía. Casi todas a −70 dB o menos; en varias, alguna voz queda desplazada milésimas de segundo porque ahora se calcula menos por adelantado y los cambios de tono llegan antes.
- Órdenes del juego: 87 cargar canción en un hueco, 82 pasar el hueco a la pista, 91 tocar, 92 parar, 93 fundir, 95 volumen (100 = normal), 101/102 repetir sí/no.
- Prueba: `NL2_MUSICA=work/musica` guarda 60 s de cada canción en WAV; `NL2_SOLO=,2,5,` elige cuáles. Con `NL2_MUSICA=no` solo mide lo que cuesta cada una; vale también en la Vita con `--entorno`.
