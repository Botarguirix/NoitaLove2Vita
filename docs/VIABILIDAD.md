# Viabilidad: Noitu Love 2: Devolution en PS Vita (27-12-2026)

Leyenda: ✅ visto en la consola · 🖥️ medido en PC · ⚠️ estimación sin confirmar. **Todavía no hay nada probado en la Vita ni en Vita3K.**

## Copia
| Dato | Valor |
|---|---|
| Tienda | Steam, App ID 207530, build 30041, versión 1.3 Steam |
| `nl2.exe` | 7 906 048 bytes · `43fec556a7f7620f267ea8bb2b568d5d5b6767b7ccc36fac3b76ab1243e6b0cf` |
| `nl2.wgm` | 4 284 578 bytes · `fb6b86223e1809f95261225aada6228b7990b1c81a390c486bab3c8f7192b559` |
| `config.exe` | 498 764 bytes · `0f5796c7f432ac89f55b63c6db4de7a9f9243e6565a08aaa7c4feda1c42164fc` (no hace falta en la Vita) |
| `Readme.txt` | 5 744 bytes · `28fc6878e9cc73891da3d2e38a3f148ee0061404855bae3f2268c0069a70f4aa` |
| Legalidad | Instalada por Steam; los 4 archivos suman exactamente lo que declara Steam (12 695 134 bytes). Sin señales de crack. Los datos no van cifrados: no hay protección que saltarse |

## Qué hay dentro 🖥️
| Pieza | Medida |
|---|---|
| Motor | Multimedia Fusion 2, build 249 ANSI. Dibujo original por DirectDraw/GDI: **sin sombreadores ni 3D** |
| Lógica | 15 escenas, 24 038 grupos de reglas (50 488 condiciones, 67 029 acciones), legibles como datos |
| Escena mayor | Nivel 6: 3 710 grupos y 4 916 objetos colocados |
| Funciones distintas | 62 condiciones, 131 acciones, 81 expresiones; 11 extensiones |
| Movimientos internos | Solo uno: «bola que rebota», en 83 objetos |
| Pantalla y ritmo | 320×240 a 60 pasos por segundo |
| Imágenes | 3 600, 22,3 Mpx: **85 MiB todo el juego sin comprimir** |
| Imágenes por nivel | De 6 a 23 MiB (el mayor, nivel 5). El recuento localiza 3 036 de las 3 600: puede subir algo |
| Efectos de sonido | 67, 4,1 MiB |
| Música | 24 módulos de Impulse Tracker, de 6 a 14 canales, con banco de instrumentos común (4,2 MB). Las 24 partituras se descomprimen bien; falta leer el banco de instrumentos |

## Rutas
| Ruta | Trabajo | Riesgo | fps |
|---|---|---|---|
| **Motor propio en C++ que lee los archivos originales e interpreta sus reglas** | Alto | Detalles finos del motor original | 60 ⚠️ |
| Traducir el `.exe` de Windows a la Vita | Muy alto | Hay que imitar Windows, y el resultado no se puede publicar | 20-40 ⚠️ |

**Elegida: motor propio.** Precedente: Pharaoh Rebirth+, misma familia de motor, 576 salas de 577 medidas a 55 fps o más ✅ (a 444/222 MHz). Tiene más reglas
por juego (53 339 grupos). Se puede aprovechar su código (MIT, del mismo usuario), copiándolo aquí y adaptando el lector al formato 249.

## Dibujo: vitaGL
| Opción | Decisión |
|---|---|
| **vitaGL** | Elegida: son dibujos planos con transparencias, y ya se usó en Pharaoh Rebirth+. Necesita `libshacccg.suprx` en la consola |
| sceGxm directo | Reserva, si las medidas lo piden. Más trabajo para una carga gráfica pequeña |
| vkvita | No: el juego no usa Vulkan y su licencia es GPL-3.0 |

Trampas actuales de vitaGL que se evitan por diseño: fallo al crear demasiados lienzos ([incidencia 183](https://github.com/Rinnegatamante/vitaGL/issues/183)) → un solo
lienzo fijo; fallos al subir texturas comprimidas ([179](https://github.com/Rinnegatamante/vitaGL/issues/179)) → no hace falta comprimir.

## Presupuesto previsto ⚠️
| Recurso | Previsión | Límite | Holgura |
|---|---|---|---|
| CPU | 6-10 ms por paso a 500 MHz | 16,7 ms | Es lo que puede ir justo [CPU-bound] |
| GPU | Menos de 5 ms | 16,7 ms | Amplia |
| RAM | 80-130 MiB | 381 MiB | Amplia |
| VRAM | 40-70 MiB | 112 MiB | Amplia |
| Audio | 0,3-0,8 ms por frame | 1 ms | Suficiente, por medir |

Núcleos: 0 lógica y dibujo · 1 sonido · 2 carga de datos · 3 (con CapUnlocker) preparar música y registro.
Si la música en vivo pasa de 1 ms, la consola la prepara una vez y la guarda ya mezclada.

## Imagen
- Por defecto: 4:3 a toda la altura (725×544), con bandas a los lados.
- Opción nítida: ×2 exacto (640×480).
- **Lo más ambicioso:** pantalla completa 960×544 enseñando 480×272 del nivel, a ×2 exacto. Riesgo: enemigos, límites y marcadores pensados para 320×240. Experimento aparte, después de tener el juego completo.

## Qué irá justo
1. **CPU** en los niveles 3, 5 y 6 con muchos enemigos y choques.
2. **Fidelidad:** golpes, rebotes y orden de las reglas. Se compara con el original en PC.
3. **Apuntado:** es un juego de ratón. Es lo que más ajuste necesitará con las manos del usuario.

## Qué se podrá publicar
El VPK con solo el motor: lee `nl2.exe` y `nl2.wgm` de cada persona. No necesita convertidor de PC. No se publican datos, música ni textos del juego.

## Documentación consultada
- VitaSDK: [táctil](https://docs.vitasdk.org/group__SceTouchUser.html) (hasta 8 puntos, delantero y trasero) y [movimiento](https://docs.vitasdk.org/group__SceMotionUser.html).
- [vitaGL](https://github.com/Rinnegatamante/vitaGL) (último cambio 18-12-2026; la instalada es del 17-10-2026) · [vkvita](https://github.com/DrDecki/vkvita).
- [psp2-tooling](https://github.com/Grarak/psp2-tooling): solo Linux; en consolas normales pide módulos de DevKit que hay que conseguir aparte. No se usa.
- [DMR](https://github.com/GrapheneCt/DMR) (hasta 381 MiB, probado solo en 3.65) · [CapUnlocker](https://github.com/GrapheneCt/CapUnlocker) (cuarto núcleo).
- Wiki: [gráfica SGX543MP4+](https://playstationdev.wiki/psvitadevwiki/Graphics) por baldosas; [128 MB de VRAM](https://playstationdev.wiki/psvitadevwiki/index.php/Hardware).
