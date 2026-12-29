# Noitu Love 2 PS Vita: comprueba tu copia del juego y deja en "salida" lo que hay que pasar a la consola.
param([string]$Juego = "${env:ProgramFiles(x86)}\Steam\steamapps\common\Noitu Love 2 Devolution", [string]$Vpk = "")
$ErrorActionPreference = 'Stop'
$aqui = $PSScriptRoot
$admitidos = @{
    'nl2.exe' = '43fec556a7f7620f267ea8bb2b568d5d5b6767b7ccc36fac3b76ab1243e6b0cf'
    'nl2.wgm' = 'fb6b86223e1809f95261225aada6228b7990b1c81a390c486bab3c8f7192b559'
}
foreach ($n in $admitidos.Keys) {
    $r = Join-Path $Juego $n
    if (-not (Test-Path -LiteralPath $r)) { Write-Host "No encuentro $n en: $Juego`nArrastra la carpeta del juego encima de PREPARAR.bat."; exit 1 }
    if ((Get-FileHash -LiteralPath $r -Algorithm SHA256).Hash -ne $admitidos[$n]) { Write-Host "$n no es el de la version admitida: Steam 1.3 (build 30041). No se ha hecho nada."; exit 1 }
}
$datos = Join-Path $aqui 'salida\ux0\data\noitulove2\data'
New-Item -ItemType Directory -Force $datos | Out-Null
foreach ($n in $admitidos.Keys) { Copy-Item -LiteralPath (Join-Path $Juego $n) -Destination $datos -Force }
Write-Host "Datos comprobados y copiados en: $(Join-Path $aqui 'salida')"

# Imagenes propias para la portada de la Vita (opcional): carpeta "imagenes" junto a este programa
$huecos = [ordered]@{ 'icon0.png' = @(128,128,'sce_sys/icon0.png'); 'pic0.png' = @(960,544,'sce_sys/pic0.png')
    'bg.png' = @(840,500,'sce_sys/livearea/contents/bg.png'); 'startup.png' = @(280,158,'sce_sys/livearea/contents/startup.png') }
$mias = @($huecos.Keys | Where-Object { Test-Path -LiteralPath (Join-Path $aqui "imagenes\$_") })
if ($mias.Count -eq 0) { Write-Host "Sin imagenes propias: instala el VPK publico tal cual."; exit 0 }
foreach ($n in $mias) {
    $b = [IO.File]::ReadAllBytes((Join-Path $aqui "imagenes\$n"))
    $w = $b[18] * 256 + $b[19]; $h = $b[22] * 256 + $b[23]
    if ($b[1] -ne 0x50 -or $w -ne $huecos[$n][0] -or $h -ne $huecos[$n][1] -or $b[24] -ne 8 -or $b[25] -ne 3) {
        Write-Host "$n tiene que ser PNG de $($huecos[$n][0])x$($huecos[$n][1]) con 256 colores (8 bits con paleta)."; exit 1 }
}
if (-not $Vpk) { $Vpk = (Get-ChildItem -LiteralPath $aqui -Filter 'NoituLove2Vita_*.vpk' | Select-Object -First 1).FullName }
if (-not $Vpk) { Write-Host "Pon el VPK publico (NoituLove2Vita_vX.Y.Z.vpk) junto a este programa."; exit 1 }
$sale = Join-Path $aqui 'salida\NoituLove2Vita_personal.vpk'
Copy-Item -LiteralPath $Vpk -Destination $sale -Force
Add-Type -AssemblyName System.IO.Compression, System.IO.Compression.FileSystem
$z = [IO.Compression.ZipFile]::Open($sale, 'Update')
try { foreach ($n in $mias) { $d = $huecos[$n][2]; $z.GetEntry($d).Delete(); [IO.Compression.ZipFileExtensions]::CreateEntryFromFile($z, (Join-Path $aqui "imagenes\$n"), $d) | Out-Null } }
finally { $z.Dispose() }
Write-Host "VPK personal: $sale`nLleva el mismo programa que el publico y tus imagenes: $($mias -join ', '). No lleva datos del juego."
