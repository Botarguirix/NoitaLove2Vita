# Controles

**Estado (28-12-2026):** programados. Comprobados 🖥️ en PC con botones de Vita simulados: menú del título y tutorial completo (correr, saltar, agacharse, salto de pared, gancho, golpear, volar al enemigo, especiales, carga, lanzar, escudo y salir con START).
Sin probar: pantalla táctil, panel trasero, giro, pausa con guardado, y todo lo demás en una consola. Sin programar: las ayudas de puntería.

Los textos, avisos y dibujos del juego ya nombran los botones de la Vita (`src/vita_textos.cpp`). Se revisaron los 195 textos hablados: ninguno menciona teclado, ratón ni clic. Los créditos conservan el agradecimiento del autor a «The Computer Mouse».

El original se juega con teclado y ratón. Los controles de la Vita producen **las mismas teclas y movimientos de ratón**: las reglas del juego no cambian.

## Qué pide el juego
| Original | Para qué |
|---|---|
| A/D o flechas | Correr |
| W o arriba | Saltar, saltar en la pared, soltarse de ganchos |
| S o abajo | Agacharse, soltarse de ganchos |
| Clic izquierdo | Golpear; sobre un enemigo, volar hacia él; sobre un gancho verde, agarrarse |
| Mantener clic izquierdo | Cargar un ataque hacia la mira, o lanzar al enemigo |
| Clic derecho quieto | Escudo |
| Clic derecho + gesto izquierda/derecha/arriba | Movimientos especiales (también con doble toque de dirección) |
| Intro / Esc | Pausa / volver |

## Vita
| Control | Acción |
|---|---|
| Stick izquierdo o cruceta | Correr y agacharse |
| ✕ | Saltar |
| Stick derecho | Mover la mira |
| R o □ | Golpear; mantener para cargar |
| L | Escudo |
| ○ + dirección | Movimiento especial hacia ese lado |
| △ | Movimiento especial hacia arriba |
| L + R a la vez | Saltar el diálogo |
| START | Pausa; en el tutorial, salir |
| ○ en pausa | Guardar y salir |
| SELECT | Opciones del port (MODS) |
| **Tocar la pantalla** | La mira va ahí y golpea: tocar un enemigo es volar hacia él. Mantener carga; soltar lanza |
| **Panel trasero, deslizar** izquierda/derecha/arriba | Movimientos especiales, sin soltar los sticks |
| **Giro de la consola** | Ajuste fino de la mira. Apagado al principio; se enciende en MODS |

## Ayudas de puntería (sin programar; se podrán apagar)
- La mira frena un poco al pasar sobre un enemigo o un gancho.
- Un toque cerca de un enemigo cuenta como tocarlo: en pantalla son pequeños.

## Menús
Cruceta para ir de opción en opción y ✕ para aceptar, o tocar directamente.

## A decidir jugando
Velocidad de la mira, fuerza de la ayuda, zona del panel trasero que se ignora y si el giro resulta cómodo.
