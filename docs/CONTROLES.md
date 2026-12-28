# Controles

**Estado (28-12-2026):** programados y comprobados 🖥️ en PC con botones, toques, gestos y giro simulados: menús, tutorial, pausa con guardado, «Continue», Game Over, Records, final y los tres personajes. En una consola no se ha probado nada.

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
| △ | Movimiento especial hacia arriba. **Con Almond, recargar** (en el original hay que llevar la mira al borde de abajo, y también vale) |
| L + R a la vez | Saltar el diálogo |
| START | Pausa; en el tutorial, salir |
| ○ mantenido + dirección, con Almond | Levantarlo y llevarlo por el aire mientras quede energía (en el original: botón derecho sobre él y arrastrar; con L también vale) |
| ○ en pausa | Preguntar si guardar y salir. La mira empieza en «No»; otra vez ○ también es «No» |
| SELECT | Opciones del port (MODS) |
| **Tocar la pantalla** | La mira va ahí y golpea: tocar un enemigo es volar hacia él. Mantener carga; soltar lanza |
| **Panel trasero, deslizar** izquierda/derecha/arriba | Movimientos especiales, sin soltar los sticks |
| **Giro de la consola** | Ajuste fino de la mira. Apagado al principio; se enciende en MODS |

## Ayudas de puntería (encendidas; se apagan en MODS)
- La mira frena a casi la mitad cuando está a menos de 6 puntos de un enemigo o un gancho.
- Un golpe o un toque a menos de 14 puntos de su borde va al blanco.
- El golpe sale 2 pasos (0,03 s) después de recolocar la mira: el juego necesita verla ya encima para agarrarse a un gancho.

## Menús
Cruceta para ir de opción en opción y ✕ para aceptar, o tocar directamente. Si la flecha está fuera de las opciones, ✕ la lleva a la más cercana y el siguiente ✕ la elige.

## A decidir jugando
Velocidad de la mira, fuerza de la ayuda, zona del panel trasero que se ignora y si el giro resulta cómodo.
