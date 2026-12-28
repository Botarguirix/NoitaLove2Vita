# Noitu Love 2: Devolution PS Vita — Roadmap

Leyenda: ✅ visto en la Vita · 🖥️ solo en PC o Vita3K · ⬜ pendiente · ⚠️ estimación.

**Estado (28-12-2026): título, menú y tutorial completo en PC y en el Vita3K propio, manejados solo con botones de la Vita. Música original puesta. Nada probado aún en la consola.** Cómo seguir: [CHECKPOINT](CHECKPOINT.md)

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
| F4 | Controles completos: botones, mira, táctil, panel trasero, giro y ayudas. Botones y mira comprobados; textos y dibujos adaptados; ayudas sin programar | 🖥️ en parte |
| F5 | Niveles 1 a 6 y final, con jefes, escenas, puntuación, récords y guardado | ⬜ |
| F6 | **Juego al 100 % en Vita3K**, comparado con el original | ⬜ |
| F7 | Consola real: instalar, medir y recorrer todos los niveles a 60 fps | ⬜ |
| F8 | Pantalla de carga, LiveArea, fuentes en MODS, logros locales | ⬜ |
| F9 | Experimento de pantalla completa 480×272 a ×2 | ⬜ |
| F10 | Publicación: VPK solo con el motor, y zip personal para otra Vita | ⬜ |

## Personajes que hay que probar
Las reglas del nivel 1 distinguen a Xoda, Rilo y Almond, cada uno con movimientos propios: recorrer el juego con los tres. ⬜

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

## Recortes hechos (desactivables)
Ninguno.
