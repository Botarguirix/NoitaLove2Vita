#!/usr/bin/env bash
# Jugador automatico por varios niveles a la vez: niveles.sh etiqueta PASOS "4 5 6" [mas opciones]. Resumen al final; fotos en work/fotos/etiqueta+nivel.png
cd "$(dirname "$0")/.."; t=$1; p=$2; L=$3; shift 3; X=${EXE:-build/pc/noitu.exe}; C=work/exe_$t.exe; cp "$X" "$C"
for e in $L; do (EXE=$C COL=${COL:-6} T=${T:-300} bash tools/pc.sh $t$e --escena $e --glob 9=$((e-4)) --pasos $p --nivel --inmortal --fotos $((p/24))-$p/$((p/24)) "$@" >/dev/null; echo "== $e $(tail -1 work/fotos/$t$e.log | cut -c1-90)"; grep -E "empujon|ayuda|jefe|nivel\] [0-9]+ escena|sin hacer|caida|error|suena" work/fotos/$t$e.log | cut -c1-150 | tail -${N:-25}) & while [ $(jobs -rp | wc -l) -ge ${H:-3} ]; do sleep 1; done; done; wait
