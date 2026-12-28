# Noitu Love 2: Devolution PS Vita — Roadmap

Leyenda: ✅ visto en la Vita · 🖥️ solo en PC o Vita3K · ⬜ pendiente · ⚠️ estimación.

**Estado (28-12-2026): el juego se recorre entero en PC, del nivel 1 a los créditos, con un jugador automático que no muere y recibe ayudas en algunos jefes y pasos. Nada probado aún en la consola.** Cómo seguir: [CHECKPOINT](CHECKPOINT.md)

## Decisiones del usuario
| Decisión | Resultado |
|---|---|
| Ruta | ✔ Motor propio que lee los archivos originales + vitaGL ([VIABILIDAD](VIABILIDAD.md)) |
| fps | ✔ 60 fijos |
| Repositorio | ✔ Privado; se sube al acabar cada hito (autorizado el 28-12-2026) |
| Descargar DUMB (reproductor de música, el mismo que usa el juego) | ✔ Autorizado el 28-12-2026. Copia sin cambios en `terceros/dumb` (commit 396caa4) |
| Reparto de controles | Programado, ver [CONTROLES](CONTROLES.md) |

## Fases
| # | Fase | Estado |
|---|---|---|
| F0 | Copia comprobada, motor identificado, informe y controles propuestos | 🖥️ |
| F1 | Lector de `nl2.exe` y `nl2.wgm`: 15 escenas, 3600 imágenes y los sonidos se leen, y también las 24 canciones con sus instrumentos | 🖥️ |
| F2 | Introducción, título, menú y tutorial completo | 🖥️ |
| F3 | Vita3K propio en `work/vita3k`: arranca y se completa el tutorial. Falta ver la ampliación a pantalla en la ventana | 🖥️ en parte |
| F4 | Controles completos: botones, mira, táctil, panel trasero, giro y ayudas. Todo comprobado en PC con entradas simuladas; falta la mano de una persona | 🖥️ |
| F5 | Niveles 1 a 6 y final, con jefes, escenas, créditos, desbloqueos, Game Over, récords y guardado: recorridos en PC por el jugador automático (ver «Cómo se comprobó»). Falta que los juegue una persona | 🖥️ en parte |
| F6 | **Juego al 100 % en Vita3K**, comparado con el original | ⬜ |
| F7 | Consola real: instalar, medir y recorrer todos los niveles a 60 fps | ⬜ |
| F8 | Pantalla de carga, LiveArea, fuentes en MODS, logros locales | ⬜ |
| F9 | Experimento de pantalla completa 480×272 a ×2 | ⬜ |
| F10 | Publicación: VPK público solo con el motor, programa para sacar el VPK personal desde la copia propia y README al día (guías comunes [35](https://github.com/Botarguirix/VitaComun4Claude/blob/main/conocimiento/35_HERRAMIENTA_DEL_VPK_PERSONAL.md) y [36](https://github.com/Botarguirix/VitaComun4Claude/blob/main/conocimiento/36_RELEASE_VPK_PUBLICO_HERRAMIENTA_Y_README.md)). Pide permiso aparte | ⬜ |

## Personajes que hay que probar
Las reglas del nivel 1 distinguen a Xoda, Rilo y Almond, cada uno con movimientos propios. Xoda: juego entero 🖥️. Rilo y Almond: 16 000 pasos (4,5 minutos) desde el principio de cada nivel, sin caídas 🖥️; el juego entero con ellos, ⬜. El nivel 4 se juega siempre con Xoda.

## Cómo se comprobó el juego entero (y qué no prueba)
- Cada nivel se empezó desde un punto de control y se siguió hasta su final; no es una sola partida seguida.
- El jugador automático no pierde vida. Cuando se atasca, se le lleva por el camino libre (`[empujon]`); si no daña a un jefe en 35 segundos, se le quita vida al jefe (`[ayuda]`). Todo queda anotado en el registro.
- Sirve para ver que reglas, jefes, escenas y dibujos funcionan. **No demuestra** que cada paso y cada jefe se puedan superar a mano: eso hay que jugarlo.

## Riesgos abiertos
- Coste de la música: en el PC, las canciones 9 y 13 cuestan el doble o más que el resto. En la Vita puede pasar de 1 ms por frame; hay que medirlo en la consola. Si se pasa: menos voces a la vez o interpolación más simple.
- Velocidad de la lógica en los niveles 3, 5 y 6: solo se sabrá en la consola.
- 564 imágenes sin localizar todavía (probablemente marcadores y cajas de texto).
- Disco del PC: quedaban 15 GB libres de 476.

## Builds
| Fecha | VPK (SHA-256) | RAM pico | VRAM pico | Audio | Núcleos 0/1/2/3 | fps | Relojes | Estado |
|---|---|---|---|---|---|---|---|---|
| 28-12-2026 | jugar `861682fc34388cfd…`, pruebas `4e78c2556520a5ec…` | montón 9,1 de 96 MiB; total sin medir | sin medir (Vita3K da cifras falsas) | sin medir | sin medir | 60 pasos/s en Vita3K; no vale como velocidad | — | 🖥️ tutorial completo |
| 28-12-2026 | jugar `4d0872783e8136eb…`, pruebas `337a2f1ec4cc25b1…` | montón 15,9 de 96 MiB en el nivel 1, medido antes de sonar la canción; total sin medir | sin medir (Vita3K da cifras falsas) | sin medir en consola; en Vita3K, música ~1-2 ms por bloque de 21 ms | sin medir | 60 pasos/s en Vita3K; no vale como velocidad | — | 🖥️ música original y comienzo del nivel 1 |
| 28-12-2026 | jugar `edae4767c3e4c692…`, pruebas `986a1ae30437e176…` | montón 17,7 de 96 MiB como máximo en los niveles 1 a 6 y el final; total sin medir | sin medir (Vita3K da cifras falsas) | sin medir en consola | sin medir | 60 pasos/s en Vita3K con el PC cargado; no vale como velocidad | — | 🖥️ 40 s de cada nivel y del final en Vita3K sin fallos; juego entero en PC |

## Recortes hechos (desactivables)
Ninguno.
