# Noitu Love 2: Devolution PS Vita — Roadmap

Leyenda: ✅ visto en la Vita · 🖥️ solo en PC o Vita3K · ⬜ pendiente · ⚠️ estimación.

**Estado (28-12-2026): funciona en una Vita real (.76) a 60 fps en tramos de unos 30 segundos de los seis niveles y del final. El recorrido entero, con jugador automático que no muere y recibe ayudas, está hecho en PC y en Vita3K. Falta que lo juegue una persona.** Cómo seguir: [CHECKPOINT](CHECKPOINT.md)

## Decisiones del usuario
| Decisión | Resultado |
|---|---|
| Ruta | ✔ Motor propio que lee los archivos originales + vitaGL ([VIABILIDAD](VIABILIDAD.md)) |
| fps | ✔ 60 fijos |
| Repositorio | ✔ Privado; se sube al acabar cada hito (autorizado el 28-12-2026) |
| Descargar DUMB (reproductor de música, el mismo que usa el juego) | ✔ Autorizado el 28-12-2026. Copia en `terceros/dumb`, con la mezcla acelerada para la Vita (commit 396caa4) |
| Reparto de controles | Programado, ver [CONTROLES](CONTROLES.md) |

## Fases
| # | Fase | Estado |
|---|---|---|
| F0 | Copia comprobada, motor identificado, informe y controles propuestos | 🖥️ |
| F1 | Lector de `nl2.exe` y `nl2.wgm`: 15 escenas, 3600 imágenes y los sonidos se leen, y también las 24 canciones con sus instrumentos | 🖥️ |
| F2 | Introducción, título, menú y tutorial completo | Introducción, título y menú ✅; tutorial 🖥️ |
| F3 | Vita3K propio en `work/vita3k`: arranca y se completa el tutorial. La ampliación a pantalla ya se ha visto bien en la consola | 🖥️ |
| F4 | Controles completos: botones, mira, táctil, panel trasero, giro y ayudas. Todo comprobado en PC con entradas simuladas; falta la mano de una persona | Botones, L + R, pausa y menús ✅ (pulsados a distancia); mira, táctil, panel trasero y giro 🖥️ |
| F5 | Niveles 1 a 6 y final, con jefes, escenas, créditos, desbloqueos, Game Over, récords y guardado: recorridos en PC por el jugador automático (ver «Cómo se comprobó»). Falta que los juegue una persona | 🖥️ en parte |
| F6 | **Juego al 100 % en Vita3K**, comparado con el original | ⬜ |
| F7 | Consola real: instalar, medir y recorrer todos los niveles a 60 fps | ✅ en parte: instalado y medido en los seis niveles y el final; falta recorrerlos enteros |
| F8 | Pantalla de carga con la versión y aviso si faltan los archivos (vistos en PC); 15 letras en MODS, también en los diálogos (PC y Vita3K); LiveArea ya estaba. Logros: el juego original no tiene, no se inventan | 🖥️ |
| F9 | Experimento de pantalla completa 480×272 a ×2 | ⬜ |
| F10 | Release 0.1.0 (preliminar, repositorio privado): VPK sin datos del juego, herramienta que comprueba la copia y prepara los datos (y el VPK personal con imágenes propias; probada en PC, ese VPK no probado en Vita) y zip para otra Vita en `build/zip_vita` (no probado en una Vita limpia). Antes de hacerlo público: redactar de otra forma las frases cortas del juego que `vita_textos.cpp` usa para buscar y rotular | 🖥️ |

## Pantalla y letra (regla común 38, 28-12-2026)
- La pantalla es fija: 4:3 a toda la altura, con píxeles parejos. Se quitaron de MODS «Pantalla» y «Píxeles».
- «Letra: Original» es lo de fábrica. Con otra, cada letra se pinta en el hueco de la original: se lee, pero menos nítida, porque el juego dibuja a 320×240.
- Sin las cuatro letras del sistema de la Vita (su formato no lo lee el dibujo actual). Cada uno puede añadir `.ttf` en `ux0:data/noitulove2/fuentes/`.

## Personajes que hay que probar
Las reglas del nivel 1 distinguen a Xoda, Rilo y Almond, cada uno con movimientos propios. Xoda: juego entero 🖥️. Rilo y Almond: niveles 1, 2, 3, 5, 6 y final terminados por el jugador automático, con ayuda en los jefes 🖥️. El nivel 4 se juega siempre con Xoda.

## Cómo se comprobó el juego entero (y qué no prueba)
- Los niveles se empezaron desde un punto de control y se siguieron hasta su final. Además, desde el principio y seguidos: Xoda 1, 2 y 3; Almond 1 y 2; Rilo el 1 en la dificultad más alta. No hay aún una sola partida de principio a fin.
- El jugador automático no pierde vida. Cuando se atasca, se le lleva por el camino libre (`[empujon]`); si no daña a un jefe en 35 segundos, se le quita vida al jefe (`[ayuda]`). Todo queda anotado en el registro.
- Sirve para ver que reglas, jefes, escenas y dibujos funcionan. **No demuestra** que cada paso y cada jefe se puedan superar a mano: eso hay que jugarlo.

- En Vita3K, con Xoda y desde un punto de control: los seis niveles, el final, los créditos y el álbum, sin caídas; montón máximo 18,7 de 96 MiB (VPK `986a1ae30437e176…`). El arreglo de Almond, visto con el VPK `36b15ff7bf5457d3…`.
- El jefe del nivel 4 (300 puntos) cae sin ayuda: hay que mantener R y pasar la mira por los dos electrodos y su brazo.

## Riesgos abiertos
- Coste de la música en la Vita, a 444 MHz: en los tramos medidos de los niveles, 1 ms por fotograma o menos. Pasan de 1 ms de media cuatro canciones: la 13 (jefe del final, 1,8), la 9 (créditos, 1,4), la 22 (jefe del nivel 6, 1,3) y la 16 (jefe del nivel 4, 1,1). Medidas solas, sin jugar. No quitan fps: van en otro núcleo. Se puede seguir con los instrumentos en estéreo y los bucles cortos.
- Partidas largas en la consola: sin probar. Los tramos medidos duran unos 30 segundos.
- 564 imágenes sin localizar todavía (probablemente marcadores y cajas de texto).
- Disco del PC: quedaban 15 GB libres de 476.

## Builds
| Fecha | VPK (SHA-256) | RAM pico | VRAM pico | Audio | Núcleos 0/1/2/3 | fps | Relojes | Estado |
|---|---|---|---|---|---|---|---|---|
| 28-12-2026 | jugar `861682fc34388cfd…`, pruebas `4e78c2556520a5ec…` | montón 9,1 de 96 MiB; total sin medir | sin medir (Vita3K da cifras falsas) | sin medir | sin medir | 60 pasos/s en Vita3K; no vale como velocidad | — | 🖥️ tutorial completo |
| 28-12-2026 | jugar `4d0872783e8136eb…`, pruebas `337a2f1ec4cc25b1…` | montón 15,9 de 96 MiB en el nivel 1, medido antes de sonar la canción; total sin medir | sin medir (Vita3K da cifras falsas) | sin medir en consola; en Vita3K, música ~1-2 ms por bloque de 21 ms | sin medir | 60 pasos/s en Vita3K; no vale como velocidad | — | 🖥️ música original y comienzo del nivel 1 |
| 28-12-2026 | jugar `edae4767c3e4c692…`, pruebas `986a1ae30437e176…` | montón 17,7 de 96 MiB como máximo en los niveles 1 a 6 y el final; total sin medir | sin medir (Vita3K da cifras falsas) | sin medir en consola | sin medir | 60 pasos/s en Vita3K con el PC cargado; no vale como velocidad | — | 🖥️ 40 s de cada nivel y del final en Vita3K sin fallos; juego entero en PC |
| 28-12-2026 | jugar `b700d92ddea59587…`, pruebas `36b15ff7bf5457d3…` | montón 17,4 de 96 MiB en el nivel 6; total sin medir | sin medir | sin medir | sin medir | — | — | Arreglo de Almond en el nivel 6 y su nuevo mando para volar |
| 28-12-2026 | jugar `0da7c65c11c58ea4…`, pruebas `18a09e35f79ff278…` | 273 MiB reservados en total; montón 17,7 de 96 | 21,9 MiB de texturas y dibujo dentro de los 96 de vitaGL. **vitaGL y el sistema reservan los 112 enteros** | de 0,4 a 1,0 ms por fotograma en los niveles (el nivel 1 y el 2, 0,8 y 0,6) | 28 / 7 / 1 / 15 % como máximo | 59,9 a 60. Lógica 1,7-3,6 ms y dibujo 0,6-1,4 ms de 16,7 | 444/222 (los pone el juego) | ✅ Vita .76, 7 tramos con jugador automático. Los únicos fotogramas largos: la carga del nivel y el cálculo de ruta del jugador automático |

| 28-12-2026 | jugar `aed3cf247baf918b…`, pruebas `15beb29e241212e0…` | montón 15,8 de 96 MiB en el tutorial (Vita3K); total sin medir | sin medir | sin medir en consola | sin medir | — | — | 🖥️ pantalla de carga, pantalla fija y letras en MODS |

| 28-12-2026 | jugar `aed3cf247baf918b…` (la misma de arriba) | 273 MiB reservados; montón 14,2 de 96 | 17,9 MiB en uso; **vitaGL y el sistema reservan los 112 enteros** | de 0,5 a 1,0 ms por bloque de música en la introducción (un pico de 20,7 al cargar la canción) | 16 / 12 / 10 / 20 % | 60 | 444/222 (los pone el juego) | ✅ Vita .73, solo la introducción |

## Fallos del juego original corregidos
- **Nivel 6 con Almond:** al seguir desde el segundo punto de control, tras vencer al robot falta la regla que abre la pantalla (Xoda y Rilo la tienen) y la partida se queda encerrada. El port pone el mismo límite que usan ellos. Deducido de las reglas del juego; no se ha comparado con el original en marcha. `[arreglo]` en el registro.

## Recortes hechos (desactivables)
Ninguno.
