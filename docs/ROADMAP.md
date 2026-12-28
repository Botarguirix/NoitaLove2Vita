# Noitu Love 2: Devolution PS Vita — Roadmap

Leyenda: ✅ visto en la Vita · 🖥️ solo en PC o Vita3K · ⬜ pendiente · ⚠️ estimación.

**Estado (28-12-2026): en el PC se ven la introducción y la pantalla de título. Nada probado aún en Vita3K ni en la consola.**

## Decisiones del usuario
| Decisión | Resultado |
|---|---|
| Ruta | ✔ Motor propio que lee los archivos originales + vitaGL ([VIABILIDAD](VIABILIDAD.md)) |
| fps | ✔ 60 fijos |
| Repositorio | ✔ Privado; se sube al acabar cada hito (autorizado el 28-12-2026) |
| Descargar DUMB (reproductor de música, el mismo que usa el juego) | Sin responder: GitHub `kode54/dumb`, 1,2 MB |
| Reparto de controles | Propuesto en [CONTROLES](CONTROLES.md) |

## Fases
| # | Fase | Estado |
|---|---|---|
| F0 | Copia comprobada, motor identificado, informe y controles propuestos | 🖥️ |
| F1 | Lector de `nl2.exe` y `nl2.wgm`: 15 escenas, 3600 imágenes y los sonidos se leen; falta el banco de instrumentos de la música | 🖥️ en parte |
| F2 | Introducción y título vistos en PC; faltan menús y tutorial | 🖥️ en parte |
| F3 | Vita3K propio en `work/vita3k`: arranca, título y tutorial | ⬜ |
| F4 | Controles completos: botones, mira, táctil, panel trasero, giro y ayudas | ⬜ |
| F5 | Niveles 1 a 6 y final, con jefes, escenas, puntuación, récords y guardado | ⬜ |
| F6 | **Juego al 100 % en Vita3K**, comparado con el original | ⬜ |
| F7 | Consola real: instalar, medir y recorrer todos los niveles a 60 fps | ⬜ |
| F8 | Pantalla de carga, LiveArea, fuentes en MODS, logros locales | ⬜ |
| F9 | Experimento de pantalla completa 480×272 a ×2 | ⬜ |
| F10 | Publicación: VPK solo con el motor, y zip personal para otra Vita | ⬜ |

## Personajes que hay que probar
Las reglas del nivel 1 distinguen a Xoda, Rilo y Almond, cada uno con movimientos propios: recorrer el juego con los tres. ⬜

## Riesgos abiertos
- Banco de instrumentos de la música: las partituras se abren 🖥️, el banco está sin leer.
- Velocidad de la lógica en los niveles 3, 5 y 6: solo se sabrá en la consola.
- 564 imágenes sin localizar todavía (probablemente marcadores y cajas de texto).
- Disco del PC: quedaban 15 GB libres de 476.

## Builds
| Fecha | VPK (SHA-256) | RAM pico | VRAM pico | Audio | Núcleos 0/1/2/3 | fps | Relojes | Estado |
|---|---|---|---|---|---|---|---|---|

## Recortes hechos (desactivables)
Ninguno.
