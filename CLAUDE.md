# Noitu Love 2: Devolution → PS Vita

Hablar en **español** y con palabras sencillas, sin tecnicismos con el usuario.
Antes de tocar nada: `docs/ROADMAP.md` (y `docs/CHECKPOINT.md` si existe). Cifras y ruta: `docs/VIABILIDAD.md`. Controles: `docs/CONTROLES.md`.

**Reglas básicas de todos los ports (mandan sobre lo demás):**
https://github.com/Botarguirix/VitaComun4Claude/blob/main/conocimiento/20_REGLAS_BASICAS.md
En este PC la carpeta común es `../_VitaComun` (no `D:\Proyectos\_VitaComun`). El 27-12-2026 iba 56 cambios por detrás de GitHub y tenía cambios
de otros sin subir: le faltaban, entre otras, las guías 20, 23, 25, 26, 28 y 29. Hasta que el usuario decida ponerla al día, leer las reglas en GitHub.

## Juego
- Nombre real: *Noitu Love 2: Devolution* (la carpeta del proyecto se llama NoitaLove2Vita).
- Copia legal de Steam: App ID 207530, build 30041, versión 1.3 Steam. SHA-256 en `docs/VIABILIDAD.md`.
- Motor: Multimedia Fusion 2, build 249, textos ANSI. No es el mismo formato que Pharaoh Rebirth+ (build 284 Unicode).
- El port lee `nl2.exe` y `nl2.wgm` originales, sin convertir nada en el PC. No ejecuta código del `.exe`.

## Separación entre proyectos
- Se trabaja solo en esta carpeta. De otros proyectos solo se lee; lo útil se añade a `_VitaComun` sin cambiar lo de otros.
- **Vita3K propio en `work/vita3k/`** (emulador, almacén y configuración). Nunca el de otro proyecto ni el perfil de `%APPDATA%`.
- Código propio en `src/`, herramientas en `tools/`, datos del juego y todo lo derivado en `work/` y `build/` (fuera de git).

## Reglas del encargo
- Prioridad: jugabilidad y juego completo y fiel. **Primero al 100 % en Vita3K; después, la consola.**
- **Todo debe concordar con la Vita** (pedido del usuario): textos del tutorial, menús, avisos y dibujos hablan de los botones de la Vita, nunca de teclado, ratón, clic o ESC.
- 60 pasos de lógica por segundo, siempre, como el original. Objetivo de dibujo: el que confirme el usuario (propuesto: 60 fijos).
- Relojes 500/222 MHz: los sube el usuario (más calor y desgaste). Anotar siempre con cuáles se midió.
- En cada build informar: RAM (< 381 MiB), VRAM (< 112 MiB), audio (< 1 ms por frame) y carga de cada núcleo.
- Nada «funciona» hasta verlo en la Vita. Vita3K cuenta como 🖥️ y no sirve para medir velocidad.
- Tras cada build: instalar, capturar y contar en una o dos frases qué se ve y si cumple.
- Ante un fallo: diagnóstico, arreglo, volver a probar.
- Registros con `[CPU-bound]`, `[GPU-bound]`, `[VMEM-bound]`, `[RAM-bound]` o `[bandwidth-bound]` y la causa.
- Dos VPK por compilación, con el mismo programa: el de jugar y el de pruebas.
- Nada del juego ni derivado de él en git ni en un VPK público (excepción de las reglas básicas: imágenes de icono y LiveArea).
- Pedir permiso antes de descargar (nombre, origen, tamaño), antes de cada commit, push o release, y antes de usar una consola.

## Vita
- Consolas permitidas por el usuario: .73, .74, .75, .76 y .79. Turno obligatorio con `../VitaTurnos/turnos.sh` y además `vita_reserva.sh`; soltar las dos al terminar.
- Direcciones y datos de consolas: solo en `tools/local.env`, nunca en git.
- Title ID propuestos: `NOIT00001` (jugar) y `NOIT00002` (pruebas). Datos: `ux0:data/noitulove2/`.
