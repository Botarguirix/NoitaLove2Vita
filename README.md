# Noitu Love 2: Devolution — PS Vita

Motor propio para PS Vita que lee los archivos de tu copia legal del juego (Steam). **No incluye datos del juego.**
Hecho con ayuda de IA. *Noitu Love 2: Devolution* y sus personajes son de sus autores; este port no es oficial.
[English below](#english).

**Versión 0.1.0 (preliminar).** Probada en PS Vita a 60 fps: introducción, título, menú y tramos de los seis niveles y
del final. **Falta que alguien la juegue entera a mano**; en la consola tampoco se han probado a mano la mira, el táctil,
el panel trasero, el giro ni la música. Detalle en [docs/ROADMAP.md](docs/ROADMAP.md).

## Instalar
Hace falta: Vita con HENkaku/h-encore, `libshacccg.suprx` en `ur0:data/` y el juego de Steam, versión 1.3 (build 30041).

1. Baja de la [release](../../releases) el VPK y `NoituLove2Vita_herramienta`.
2. Descomprime la herramienta y ejecuta `PREPARAR.bat` (o arrastra encima la carpeta del juego).
3. Copia `salida\ux0\data\noitulove2` a `ux0:data/noitulove2`.
4. Instala el VPK con VitaShell.

**VPK personal (opcional):** el público ya sirve. Si quieres tus propias imágenes de portada, ponlas en `imagenes\`
(ver `LEEME.txt`) junto a la herramienta y el VPK público: sale `salida\NoituLove2Vita_personal.vpk`.

Versión admitida (SHA-256):
- `nl2.exe` `43fec556a7f7620f267ea8bb2b568d5d5b6767b7ccc36fac3b76ab1243e6b0cf`
- `nl2.wgm` `fb6b86223e1809f95261225aada6228b7990b1c81a390c486bab3c8f7192b559`

Controles: [docs/CONTROLES.md](docs/CONTROLES.md). SELECT abre las opciones (MODS).

## Compilar
- PC (MSYS2 UCRT64): `cmake -G Ninja -B build/pc && ninja -C build/pc`
- Vita (VitaSDK): `cmake -G Ninja -B build/vita -DCMAKE_TOOLCHAIN_FILE=$VITASDK/share/vita.toolchain.cmake && ninja -C build/vita`

## Licencias
Código: MIT ([LICENSE](LICENSE)). Música: [DUMB](terceros/dumb) (su licencia), con cambios marcados. Letras: SIL OFL 1.1
([vita/fuentes](vita/fuentes)). `src/stb_truetype.h`: dominio público / MIT. Dibujo: vitaGL.

## English
Custom PS Vita engine that reads the files of your own Steam copy of the game. **No game data included.** Made with AI
help; unofficial. **0.1.0 (pre-release):** 60 fps on real hardware in the intro, title, menu and short stretches of all
six levels and the ending. Nobody has played it through by hand yet.

Install: you need HENkaku, `ur0:data/libshacccg.suprx` and Steam version 1.3 (build 30041). Run `PREPARAR.bat` from the
tool zip (or drop the game folder on it), copy `salida\ux0\data\noitulove2` to `ux0:data/noitulove2`, install the VPK.
Optional personal VPK: put your own LiveArea images in `imagenes\` next to the tool and the public VPK.
