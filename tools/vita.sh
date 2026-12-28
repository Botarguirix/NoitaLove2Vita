#!/usr/bin/env bash
# Prueba en la consola reservada (tools/local.env): vita.sh nombre SEGUNDOS "ordenes de noitu". Deja registro, medidas y dos fotos en work/fotos/vita/
# Antes: permiso del usuario y turno (turnos.sh y vita_reserva.sh). El VPK de pruebas ya tiene que estar instalado.
cd "$(dirname "$0")/.."; p=$(pwd -W); B=/mnt/${p:0:1}; B=${B,,}${p:2}; D=ux0:data/noitulove2; O=work/fotos/vita; mkdir -p $O; n=$1; s=$2; id=$(date +%H%M%S)
v(){ MSYS_NO_PATHCONV=1 timeout 80 bash tools/va.sh "$@"; }
v app close NOIT00002 >/dev/null; sleep 2; v fs move --yes $D/registro.txt $D/viejo_$id.txt >/dev/null; v fs move --yes $D/prueba.txt $D/prueba_$id.txt >/dev/null
if [ -n "$3" ]; then printf '%s %*s\n' "$3" $((RANDOM%200)) "" > work/prueba_vita.txt; v fs upload --yes $B/work/prueba_vita.txt $D/prueba.txt | grep -o '"verified":[a-z]*'; fi
v app launch NOIT00002 | grep -o '"status":"[a-z_]*"' | head -1; sleep $((s/2)); v screen capture --output $B/$O/${n}_1.jpg >/dev/null; v performance measure --window-ms 10000 > $O/$n.json; sleep $((s/2-10)); v screen capture --output $B/$O/${n}_2.jpg >/dev/null
v app close NOIT00002 >/dev/null; sleep 2; v fs move --yes $D/registro.txt $D/reg_$n$id.txt >/dev/null; v fs download $D/reg_$n$id.txt $B/$O/$n$id.txt | grep -o '"status":"[a-z_]*"' | head -1; mv $O/$n$id.txt $O/$n.txt
grep -oE '"percent":\{[^}]*\}|"fps":\{"value":[0-9.]*' $O/$n.json; grep -E "memoria|ritmo|error|sin hacer|fin\]" $O/$n.txt | tail -5 | cut -c1-420
