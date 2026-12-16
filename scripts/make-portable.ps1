<#
.SYNOPSIS
	Empaqueta la versión portátil de Taraseo (por usuario, sin administrador) en un zip.

.DESCRIPTION
	Reúne taraseo.dll, taraseo.x86.dll (para programas de 32 bits), taraseo.exe, TaraseoApp.exe (opcional),
	taraseo.nss, imports\**, snippets\, la licencia y el léame desde la carpeta de salida de la
	compilación (src\bin de forma predeterminada), agrega PORTABLE.txt y escribe
	Taraseo-<versión>-<arquitectura>-portable.zip.

	Compile primero el núcleo (src\Taraseo.sln); el script se detiene si falta un archivo
	requerido. Solo lee la salida de la compilación y escribe el zip: no registra ni instala nada.

.PARAMETER BinDir
	Carpeta de salida de la compilación. Predeterminada: src\bin de este repositorio.

.PARAMETER OutDir
	Carpeta donde se escribe el zip. Predeterminada: la misma que BinDir.

.PARAMETER Version
	Versión en el nombre del archivo, por ejemplo 1.0.0. Predeterminada: VERSION_MAJOR,
	VERSION_MINOR y VERSION_BUILD de src\shared\Resource.h.

.PARAMETER Arch
	Arquitectura en el nombre del archivo. Hoy solo se compila y prueba x64.

.EXAMPLE
	pwsh scripts\make-portable.ps1
	pwsh scripts\make-portable.ps1 -Version 1.0.0 -OutDir dist
#>
[CmdletBinding()]
param(
	[string]$BinDir,
	[string]$OutDir,
	[string]$Version,
	[ValidateSet('x64')]
	[string]$Arch = 'x64'
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

$repo = Split-Path -Parent $PSScriptRoot
if (-not $BinDir) { $BinDir = Join-Path $repo 'src\bin' }
$BinDir = (Resolve-Path -LiteralPath $BinDir).Path
if (-not $OutDir) { $OutDir = $BinDir }
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
$OutDir = (Resolve-Path -LiteralPath $OutDir).Path

if (-not $Version) {
	$header = Get-Content -Raw -LiteralPath (Join-Path $repo 'src\shared\Resource.h')
	$parts = foreach ($name in 'MAJOR', 'MINOR', 'BUILD') {
		$m = [regex]::Match($header, "#define\s+VERSION_$name\s+(\d+)")
		if (-not $m.Success) { throw "No se encontró VERSION_$name en src\shared\Resource.h" }
		$m.Groups[1].Value
	}
	$Version = $parts -join '.'
}
$Version = $Version.TrimStart('v')

# origen (relativo a BinDir) -> nombre en el zip
$files = [ordered]@{
	'taraseo.dll'     = 'taraseo.dll'
	'taraseo.x86.dll' = 'taraseo.x86.dll'
	'taraseo.exe'     = 'taraseo.exe'
	'taraseo.nss'     = 'taraseo.nss'
	'license.txt'     = 'LICENSE.txt'
	'readme.txt'      = 'readme.txt'
}
# Archivos opcionales (la aplicación gráfica nativa aún no forma parte de la compilación).
$optional = [ordered]@{
	'TaraseoApp.exe' = 'TaraseoApp.exe'
}
$missing = @($files.Keys | Where-Object { -not (Test-Path -LiteralPath (Join-Path $BinDir $_) -PathType Leaf) })
if (-not (Test-Path -LiteralPath (Join-Path $BinDir 'imports') -PathType Container)) { $missing += 'imports\' }
if ($missing) {
	throw ("Faltan archivos en ${BinDir}: $($missing -join ', '). Compile primero scripts\build-x86-dll.ps1 y src\Taraseo.sln (Release, x64).")
}

$name = "Taraseo-$Version-$Arch-portable"
$zip = Join-Path $OutDir "$name.zip"
$stage = Join-Path ([IO.Path]::GetTempPath()) ("$name-" + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $stage | Out-Null

try {
	foreach ($src in $files.Keys) {
		Copy-Item -LiteralPath (Join-Path $BinDir $src) -Destination (Join-Path $stage $files[$src])
	}
	foreach ($src in $optional.Keys) {
		$p = Join-Path $BinDir $src
		if (Test-Path -LiteralPath $p -PathType Leaf) {
			Copy-Item -LiteralPath $p -Destination (Join-Path $stage $optional[$src])
		}
	}
	# imports\** (solo .nss: nada más pertenece ahí)
	$importsSrc = Join-Path $BinDir 'imports'
	Get-ChildItem -LiteralPath $importsSrc -Recurse -File -Filter *.nss | ForEach-Object {
		$rel = $_.FullName.Substring($importsSrc.Length).TrimStart('\')
		$dest = Join-Path (Join-Path $stage 'imports') $rel
		New-Item -ItemType Directory -Force -Path (Split-Path -Parent $dest) | Out-Null
		Copy-Item -LiteralPath $_.FullName -Destination $dest
	}
	# snippets\ (fragmentos incluidos y su catálogo, para consulta) y snippets\rubicbg\
	# (de RubicBG, CC0-1.0, con su LICENSE.txt). Opcionales.
	$snippetsSrc = Join-Path $BinDir 'snippets'
	foreach ($sub in @('', 'rubicbg')) {
		$from = Join-Path $snippetsSrc $sub
		if (-not (Test-Path -LiteralPath $from -PathType Container)) { continue }
		$to = Join-Path (Join-Path $stage 'snippets') $sub
		New-Item -ItemType Directory -Force -Path $to | Out-Null
		Get-ChildItem -LiteralPath $from -File |
			Where-Object { $_.Extension -eq '.nss' -or $_.Name -eq 'catalog.json' -or ($sub -and $_.Name -eq 'LICENSE.txt') } |
			Copy-Item -Destination $to
	}

	$portable = @"
Taraseo ${Version}: versión portátil ($Arch)
=================================================

Copia de Taraseo por usuario. Nada de esto requiere permisos de administrador.

Instalación
-----------
1. Extraiga este zip en una carpeta que conserve, por ejemplo
       %LOCALAPPDATA%\Programs\Taraseo
   El Explorador carga taraseo.dll desde esta carpeta, por lo que no debe extraerla
   en Descargas ni en una carpeta temporal, ni moverla mientras Taraseo esté registrado.
2. Desde un símbolo del sistema en esa carpeta, ejecute:
       taraseo.exe -register -user -treat
       taraseo.exe -restart
   (-treat muestra el menú contextual clásico con Taraseo en Windows 11.)

Configuración
-------------
taraseo.nss y la carpeta imports\ de esta carpeta son los valores predeterminados.
"taraseo.exe -config:init" los copia a %APPDATA%\Taraseo, que Taraseo lee en su lugar.
taraseo.exe -status imprime el estado actual en formato JSON.

Actualización
-------------
Anule el registro y reinicie el Explorador (vea más abajo), cierre la aplicación si
está abierta, reemplace los archivos y vuelva a registrar.
taraseo.dll queda bloqueado mientras el Explorador la tiene cargada.

Desinstalación
--------------
Ejecute:
    taraseo.exe -unregister -user
    taraseo.exe -restart
Después elimine la carpeta (y %APPDATA%\Taraseo si ya no desea conservar
su configuración).

Notas
-----
- Si Taraseo también está instalado para todos los usuarios (MSI), el registro
  por usuario tiene prioridad para este usuario.
- Los binarios no están firmados digitalmente; SmartScreen puede mostrar una
  advertencia la primera vez que ejecute taraseo.exe.
"@
	Set-Content -LiteralPath (Join-Path $stage 'PORTABLE.txt') -Value ($portable -replace "`r?`n", "`r`n") -Encoding utf8 -NoNewline

	if (Test-Path -LiteralPath $zip) { Remove-Item -LiteralPath $zip -Force }
	Add-Type -AssemblyName System.IO.Compression.FileSystem
	[IO.Compression.ZipFile]::CreateFromDirectory($stage, $zip, [IO.Compression.CompressionLevel]::Optimal, $false)
}
finally {
	Remove-Item -LiteralPath $stage -Recurse -Force -ErrorAction SilentlyContinue
}

Write-Host "Se escribió $zip"
$zip
