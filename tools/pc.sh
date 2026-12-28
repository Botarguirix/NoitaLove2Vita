#!/usr/bin/env bash
# Prueba en el PC: pc.sh nombre [opciones de noitu]. Deja work/fotos/nombre.png y muestra el registro. Si se cae, dice en que lineas.
cd "$(dirname "$0")/.."; export PATH=/c/msys64/ucrt64/bin:$PATH; n=$1; shift; mkdir -p "work/fotos/$n"; rm -f "work/fotos/$n"/*.bmp
RM_PARTIDAS=${RM_PARTIDAS:-work/partidas/$n} timeout ${T:-60} "${EXE:-build/pc/noitu.exe}" --rapido --mudo --salida "work/fotos/$n" "$@" > "work/fotos/$n.log" 2>&1; echo "rc=$?"; cut -c1-${C:-260} "work/fotos/$n.log" | tail -${L:-30}
grep -oE '^\[caida\] \+[0-9a-f]+' "work/fotos/$n.log" | cut -d+ -f2 | while read a; do printf '0x%x\n' $((0x140000000+0x$a)); done | addr2line -Cfpe build/pc/noitu.exe 2>/dev/null | head -10 | cut -c1-200
ls "work/fotos/$n"/*.bmp >/dev/null 2>&1 && py -3.12 tools/hoja.py "work/fotos/$n" "work/fotos/$n.png" ${COL:-4}
