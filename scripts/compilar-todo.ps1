# SPDX-FileCopyrightText: 2026 Haggi Tlahuisca
# SPDX-License-Identifier: AGPL-3.0-only
# Additional terms apply under Section 7; see ADDITIONAL_TERMS.md.

<#
.SYNOPSIS
	Compila todo Taraseo en local (interfaz gráfica, núcleo, instalador MSI, ZIP portable y SHA256SUMS.txt).

.DESCRIPTION
	Ejecuta todo el flujo de compilación local en un solo paso desde la raíz del repositorio:
	  1. Carga automáticamente el entorno de Visual Studio 2022 / Build Tools si msbuild no está en PATH.
	  2. Compila TaraseoApp.exe con CMake/Slint (salida directa en packages\TaraseoApp.exe).
	  3. Compila taraseo.x86.dll (cuando se incluye x64).
	  4. Compila el núcleo nativo (Taraseo.dll, Taraseo.exe en packages\ y ca.dll) y el instalador MSI en packages\.
	  5. Empaqueta el ZIP portable en packages\.
	  6. Genera packages\SHA256SUMS.txt con los hashes SHA-256 de los paquetes generados.

	No registra ni instala nada en Windows.

.PARAMETER Arch
	Arquitectura a compilar: x64 (predeterminada), x86, arm64 o all (las tres).

.PARAMETER SkipApp
	Omite la recompilación de TaraseoApp.exe (útil si solo cambió el núcleo en C++ y packages\TaraseoApp.exe ya existe).

.PARAMETER SkipMsi
	Compila los binarios y el ZIP portable sin generar el instalador MSI.

.PARAMETER SkipPortable
	Compila los binarios y el MSI sin generar el ZIP portable.

.EXAMPLE
	.\scripts\compilar-todo.ps1
	.\scripts\compilar-todo.ps1 -Arch all
	.\scripts\compilar-todo.ps1 -Arch x64 -SkipApp
#>
[CmdletBinding()]
param(
	[ValidateSet('x64', 'x86', 'arm64', 'all')]
	[string]$Arch = 'x64',
	[switch]$SkipApp,
	[switch]$SkipMsi,
	[switch]$SkipPortable
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

$sw = [System.Diagnostics.Stopwatch]::StartNew()
$repo = Split-Path -Parent $PSScriptRoot
$srcDir = Join-Path $repo 'src'
$settingsDir = Join-Path $srcDir 'settings'
$packagesDir = Join-Path $repo 'packages'
$sln = Join-Path $srcDir 'Taraseo.sln'

function Write-Paso([string]$Mensaje) {
	Write-Host ""
	Write-Host "==> $Mensaje" -ForegroundColor Cyan
}

function Import-VsDevEnvironment {
	if (Get-Command msbuild -ErrorAction SilentlyContinue) {
		return
	}
	$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
	if (-not (Test-Path -LiteralPath $vswhere -PathType Leaf)) {
		throw 'No se encontró msbuild en PATH ni vswhere.exe. Abre Developer PowerShell for VS 2022 o instala Visual Studio 2022 / Build Tools.'
	}
	$vsPath = & $vswhere -latest -products * -requires Microsoft.Component.MSBuild -property installationPath
	if (-not $vsPath) {
		throw 'No se encontró una instalación de Visual Studio 2022 con MSBuild.'
	}
	$devDll = Join-Path $vsPath 'Common7\Tools\Microsoft.VisualStudio.DevShell.dll'
	if (Test-Path -LiteralPath $devDll -PathType Leaf) {
		Import-Module $devDll
		Enter-VsDevShell -VsInstallPath $vsPath -SkipAutomaticLocation -DevCmdArguments '-arch=x64 -host_arch=x64' | Out-Null
	}
	if (-not (Get-Command msbuild -ErrorAction SilentlyContinue)) {
		throw 'No se pudo cargar msbuild desde Visual Studio. Ejecuta este script desde Developer PowerShell for VS 2022.'
	}
}

# Leer versión desde src\shared\Resource.h
$header = Get-Content -Raw -LiteralPath (Join-Path $srcDir 'shared\Resource.h')
$verParts = foreach ($name in 'MAJOR', 'MINOR', 'BUILD') {
	$m = [regex]::Match($header, "#define\s+VERSION_$name\s+(\d+)")
	if (-not $m.Success) { throw "No se encontró VERSION_$name en src\shared\Resource.h" }
	$m.Groups[1].Value
}
$version = $verParts -join '.'

Write-Host "Compilación completa de Taraseo v$version (arquitectura: $Arch)" -ForegroundColor Green
Import-VsDevEnvironment
New-Item -ItemType Directory -Force -Path $packagesDir | Out-Null

$arches = if ($Arch -eq 'all') { @('x64', 'x86', 'arm64') } else { @($Arch.ToLowerInvariant()) }
$needsApp = ($arches -contains 'x64') -or ($arches -contains 'arm64')

# 1. Compilar TaraseoApp.exe (CMake + Slint) -> packages\TaraseoApp.exe
if ($needsApp -and -not $SkipApp) {
	if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) {
		throw 'No se encontró cmake en PATH. Instálalo o usa -SkipApp si packages\TaraseoApp.exe ya está compilado.'
	}
	Write-Paso 'Compilando interfaz gráfica (packages\TaraseoApp.exe)...'
	Push-Location $settingsDir
	try {
		& cmake --preset x64-release
		if ($LASTEXITCODE -ne 0) { throw "cmake --preset falló con código $LASTEXITCODE" }
		& cmake --build --preset x64-release
		if ($LASTEXITCODE -ne 0) { throw "cmake --build falló con código $LASTEXITCODE" }
	} finally {
		Pop-Location
	}
} elseif ($needsApp -and $SkipApp) {
	Write-Paso 'Omitiendo compilación de TaraseoApp.exe (-SkipApp).'
}

# 2. Compilar taraseo.x86.dll si se compila x64
if ($arches -contains 'x64') {
	Write-Paso 'Compilando biblioteca de 32 bits (src\bin\taraseo.x86.dll)...'
	& (Join-Path $PSScriptRoot 'build-x86-dll.ps1')
	if ($LASTEXITCODE -ne 0) { throw "build-x86-dll.ps1 falló con código $LASTEXITCODE" }
}

# 3 y 4. Compilar núcleo, MSI y ZIP portable por arquitectura
foreach ($a in $arches) {
	$platform = switch ($a) {
		'x64'   { 'x64' }
		'x86'   { 'Win32' }
		'arm64' { 'ARM64' }
	}
	$requireApp = if ($a -eq 'x86') { 'false' } else { 'true' }

	if ($SkipMsi) {
		Write-Paso "Compilando núcleo ($a) sin MSI..."
		& msbuild $sln '-t:dll;exe;ca' -m -p:Configuration=release -p:Platform=$platform
	} else {
		Write-Paso "Compilando núcleo e instalador MSI ($a)..."
		& msbuild $sln -m -p:Configuration=release -p:Platform=$platform -p:RequireAppExe=$requireApp
	}
	if ($LASTEXITCODE -ne 0) { throw "msbuild ($a) falló con código $LASTEXITCODE" }

	if (-not $SkipPortable) {
		Write-Paso "Empaquetando versión portable ZIP ($a)..."
		& (Join-Path $PSScriptRoot 'make-portable.ps1') -Version $version -Arch $a -OutDir $packagesDir
		if ($LASTEXITCODE -ne 0) { throw "make-portable.ps1 ($a) falló con código $LASTEXITCODE" }
	}
}

# 5. Generar packages\SHA256SUMS.txt
Write-Paso 'Generando packages\SHA256SUMS.txt...'
$artifacts = @(Get-ChildItem -LiteralPath $packagesDir -File |
	Where-Object { $_.Name -like "Taraseo-$version-*.msi" -or $_.Name -like "Taraseo-$version-*-portable.zip" } |
	Sort-Object Name)

if ($artifacts.Count -gt 0) {
	$lines = foreach ($file in $artifacts) {
		$hash = (Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash.ToLowerInvariant()
		"$hash  $($file.Name)"
	}
	$sumsPath = Join-Path $packagesDir 'SHA256SUMS.txt'
	Set-Content -LiteralPath $sumsPath -Value $lines -Encoding ASCII
}

$sw.Stop()
Write-Host ""
Write-Host "Compilación finalizada correctamente en $([math]::Round($sw.Elapsed.TotalSeconds, 1)) s." -ForegroundColor Green
Write-Host "Archivos generados en $packagesDir`:" -ForegroundColor Gray
Get-ChildItem -LiteralPath $packagesDir -File |
	Where-Object { $_.Name -in @('Taraseo.exe', 'TaraseoApp.exe', 'SHA256SUMS.txt') -or $_.Name -like "Taraseo-$version-*" } |
	Sort-Object Name |
	ForEach-Object {
		$mb = [math]::Round($_.Length / 1MB, 2)
		Write-Host ("  - {0} ({1} MB)" -f $_.Name, $mb)
	}
