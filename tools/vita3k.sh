#!/usr/bin/env bash
# VEN=20,30: fotos de la ventana en esos segundos (las del juego salen negras en este emulador)
# Prueba en el Vita3K PROPIO (work/vita3k): vita3k.sh nombre SEGUNDOS "ordenes de noitu" -> work/fotos/nombre.png y registro
cd "$(dirname "$0")/.."; R=$(pwd -W); V=work/vita3k; A=$V/almacen/ux0/data/noitulove2; n=$1; s=$2; mkdir -p $A/data; rm -f $A/0*.bmp $A/registro.txt; echo "$3" > $A/prueba.txt
sed -E "s#^pref-path:.*#pref-path: $R/$V/almacen/#; s#^show-welcome:.*#show-welcome: false#; s#^discord-rich-presence:.*#discord-rich-presence: false#; s#^backend-renderer:.*#backend-renderer: ${MOTOR:-OpenGL}#; s#^memory-mapping:.*#memory-mapping: ${MAPA:-disabled}#; s#^disable-surface-sync:.*#disable-surface-sync: ${SINSYNC:-false}#; s#^high-accuracy:.*#high-accuracy: ${PREC:-false}#" $V/emu4731/config.yml > $V/config.yml
$V/emu4731/Vita3K.exe --frontend sdl --load-config --keep-config --config-location "$R/$V/config.yml" "$R/${VPK:-build/vita/noitulove2_pruebas.vpk}" > $V/salida.log 2> $V/error.log & P=$!
for ((q=0;q<s;q++)); do sleep 1; case ",$VEN," in *,$q,*) mkdir -p work/fotos/$n; pwsh -NoProfile -File tools/ventana.ps1 -Titulo "$R/$V" -Salida work/fotos/$n/v$(printf %03d $q).png >/dev/null;; esac; kill -0 $P 2>/dev/null || break; grep -q '\[fin\]' $A/registro.txt 2>/dev/null && break; done; echo "segundos $q, vivo: $(kill -0 $P 2>/dev/null && echo si || echo no)"; kill $P 2>/dev/null; wait $P 2>/dev/null
cut -c1-${C:-330} $A/registro.txt | tail -${L:-25}; grep -a '|C|\||E|' $V/salida.log | sort | uniq -c | sort -rn | head -5 | cut -c1-220
mkdir -p work/fotos/$n; rm -f work/fotos/$n/0*.bmp; mv $A/0*.bmp work/fotos/$n/ 2>/dev/null && py -3.12 tools/hoja.py work/fotos/$n work/fotos/$n.png ${COL:-3}
