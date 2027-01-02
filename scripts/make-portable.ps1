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
	Carpeta donde se escribe el zip. Predeterminada: packages\ en la raíz del repositorio.

.PARAMETER Version
	Versión en el nombre del archivo, por ejemplo 1.0.0. Predeterminada: VERSION_MAJOR,
	VERSION_MINOR y VERSION_BUILD de src\shared\Resource.h.

.PARAMETER Arch
	Arquitectura en el nombre del archivo y selección de binarios: x64 (predeterminada), x86 o arm64.

.EXAMPLE
	pwsh scripts\make-portable.ps1
	pwsh scripts\make-portable.ps1 -Version 1.0.0 -Arch x64 -OutDir dist
	pwsh scripts\make-portable.ps1 -Version 1.0.0 -Arch x86 -OutDir dist
	pwsh scripts\make-portable.ps1 -Version 1.0.0 -Arch arm64 -OutDir dist
#>
[CmdletBinding()]
param(
	[string]$BinDir,
	[string]$OutDir,
	[string]$Version,
	[ValidateSet('x64', 'x86', 'arm64')]
	[string]$Arch = 'x64'
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

$Arch = $Arch.ToLowerInvariant()

$repo = Split-Path -Parent $PSScriptRoot
if (-not $BinDir) { $BinDir = Join-Path $repo 'src\bin' }
$BinDir = (Resolve-Path -LiteralPath $BinDir).Path
if (-not $OutDir) { $OutDir = Join-Path $repo 'packages' }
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
	'Taraseo.dll' = 'Taraseo.dll'
	'Taraseo.exe' = 'Taraseo.exe'
	'taraseo.nss' = 'taraseo.nss'
}
if ($Arch -eq 'x64') {
	# En Windows de 64 bits, los programas de 32 bits necesitan además la copia x86.
	$files['taraseo.x86.dll'] = 'taraseo.x86.dll'
}
# Archivos desde la raíz del repositorio (licencias, términos adicionales y documentación oficial)
$rootFiles = [ordered]@{
	'LICENSE'             = 'LICENSE'
	'ADDITIONAL_TERMS.md' = 'ADDITIONAL_TERMS.md'
	'PROVENANCE.md'       = 'PROVENANCE.md'
	'README.md'           = 'README.md'
	'README_EN.md'        = 'README_EN.md'
	'REUSE.toml'          = 'REUSE.toml'
}
# Archivos opcionales: TaraseoApp.exe (x64) se incluye en x64 y ARM64 (emulación), no en x86.
$optional = [ordered]@{}
if ($Arch -ne 'x86') {
	$optional['TaraseoApp.exe'] = 'TaraseoApp.exe'
}
# Busca primero en OutDir (packages\) para ejecutables compilados ahí, con respaldo en BinDir (src\bin\).
function Resolve-PackFile([string]$Name) {
	foreach ($dir in @($OutDir, $BinDir)) {
		$candidate = Join-Path $dir $Name
		if (Test-Path -LiteralPath $candidate -PathType Leaf) { return $candidate }
	}
	return $null
}

$missing = @($files.Keys | Where-Object { -not (Resolve-PackFile $_) })
$missing += @($rootFiles.Keys | Where-Object { -not (Test-Path -LiteralPath (Join-Path $repo $_) -PathType Leaf) })
if (-not (Test-Path -LiteralPath (Join-Path $BinDir 'imports') -PathType Container)) { $missing += 'imports\' }
if (-not (Test-Path -LiteralPath (Join-Path $repo 'Licencias de terceros') -PathType Container)) { $missing += 'Licencias de terceros\' }
if ($missing) {
	throw ("Faltan archivos en ${BinDir}: $($missing -join ', '). Compile primero el núcleo para la arquitectura $Arch.")
}

$name = "Taraseo-$Version-$Arch-portable"
$zip = Join-Path $OutDir "$name.zip"
$stage = Join-Path ([IO.Path]::GetTempPath()) ("$name-" + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $stage | Out-Null

try {
	foreach ($src in $files.Keys) {
		Copy-Item -LiteralPath (Resolve-PackFile $src) -Destination (Join-Path $stage $files[$src])
	}
	foreach ($src in $rootFiles.Keys) {
		Copy-Item -LiteralPath (Join-Path $repo $src) -Destination (Join-Path $stage $rootFiles[$src])
	}
	# Licencias de terceros\ (textos completos de todas las dependencias de terceros)
	$thirdPartySrc = Join-Path $repo 'Licencias de terceros'
	$thirdPartyDst = Join-Path $stage 'Licencias de terceros'
	New-Item -ItemType Directory -Force -Path $thirdPartyDst | Out-Null
	Get-ChildItem -LiteralPath $thirdPartySrc -File | Copy-Item -Destination $thirdPartyDst
	foreach ($src in $optional.Keys) {
		$p = Resolve-PackFile $src
		if ($p) {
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
       Taraseo.exe -register -user -restart
   (En Windows 11 el menú contextual completo se activa por defecto; use -notreat si desea omitirlo.)

Configuración
-------------
taraseo.nss y la carpeta imports\ de esta carpeta son los valores predeterminados.
"Taraseo.exe -config:init" los copia a %APPDATA%\Taraseo, que Taraseo lee en su lugar.
Taraseo.exe -status imprime el estado actual en formato JSON.

Actualización
-------------
Anule el registro y reinicie el Explorador (vea más abajo), cierre la aplicación si
está abierta, reemplace los archivos y vuelva a registrar.
Taraseo.dll queda bloqueado mientras el Explorador la tiene cargada.

Desinstalación
--------------
Ejecute:
    Taraseo.exe -unregister -user
    Taraseo.exe -restart
Después elimine la carpeta (y %APPDATA%\Taraseo si ya no desea conservar
su configuración).

Notas
-----
- Si Taraseo también está instalado para todos los usuarios (MSI), el registro
  por usuario tiene prioridad para este usuario.
- Los binarios no están firmados digitalmente; SmartScreen puede mostrar una
  advertencia la primera vez que ejecute Taraseo.exe.
- Licencias y código fuente: consulte LICENSE, ADDITIONAL_TERMS.md, PROVENANCE.md
  y Licencias de terceros\, o https://github.com/HaggiTlahuisca/taraseo.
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
