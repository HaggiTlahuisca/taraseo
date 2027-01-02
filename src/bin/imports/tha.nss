// SPDX-FileCopyrightText: 2026 Haggi Tlahuisca
// SPDX-License-Identifier: AGPL-3.0-only
// Additional terms apply under Section 7; see ADDITIONAL_TERMS.md.

/*
	Taraseo Herramientas de Administración: THA

	Sección de menú contextual de Taraseo con la Terminal unificada (normal y
	como administrador), Modo Dios, Administrador de tareas, sesión/energía y
	accesos sin aviso de UAC (tareas programadas).

	Los ajustes avanzados de Windows (interfaz, rendimiento, red, energía,
	servicios, privacidad, funciones de IA, notificaciones y utilidades rápidas)
	se encuentran ahora en la aplicación TaraseoApp > Taraseo Herramientas de
	Administración (THA).

	Se importa desde taraseo.nss. Para quitar un acceso, borra o comenta su
	bloque `item` o `menu`; para desactivar toda la sección, comenta
	`import 'imports/tha.nss'` en taraseo.nss.

	Los títulos principales salen de imports/lang/*.nss (claves loc.tha_*).
*/

//----------------------- TERMINAL UNIFICADA (NORMAL Y ADMINISTRADOR) -----------------------
// En el menú principal (escritorio, fondo de carpeta, carpetas y unidades).
// No se muestra en bibliotecas (.library-ms) porque no son carpetas reales.
menu(type='back|desktop|dir|drive'
	where=!(str.end(sel.raw, '.library-ms') or str.end(sel.path, '.library-ms'))
	title=title.terminal image=icon.run_with_powershell)
{
	$tip_run_admin = ["\xE1A7 " + loc.tip_run_admin_prefix + " " + this.title + " " + loc.tip_run_admin_suffix, tip.warning, 1.0]
	$has_admin = key.shift() or key.rbutton()

	$tha_prog64 = sys.var('ProgramW6432')
	$tha_pwsh_msi = if(length(tha_prog64) > 0, tha_prog64, sys.prog) + '\PowerShell\7\pwsh.exe'
	$tha_pwsh_store = user.localappdata + '\Microsoft\WindowsApps\pwsh.exe'
	$tha_pwsh = if(path.exists(tha_pwsh_msi), tha_pwsh_msi, if(package.exists("Microsoft.PowerShell_") and path.exists(tha_pwsh_store), tha_pwsh_store, ''))
	$tha_pwsh_icon = if(path.exists(tha_pwsh_msi), tha_pwsh_msi, package.path("Microsoft.PowerShell_") + '\pwsh.exe')
	$tha_pwsh_admin = if(length(tha_pwsh) > 0, tha_pwsh, 'powershell.exe')

	item(where=package.exists("WindowsTerminal")
		title=title.Windows_Terminal
		tip=tip_run_admin
		admin=has_admin
		image='@package.path("WindowsTerminal")\WindowsTerminal.exe'
		cmd='wt.exe'
		args=`-d "@sel.dir\."`)
	item(where=length(tha_pwsh) > 0
		title='PowerShell 7'
		tip=tip_run_admin
		admin=has_admin
		image=tha_pwsh_icon
		cmd=tha_pwsh
		args=`-NoExit -WorkingDirectory "@sel.dir\."`)
	item(title=title.command_prompt tip=tip_run_admin admin=has_admin image
		cmd-prompt=`/K TITLE Símbolo del sistema &ver& PUSHD "@sel.dir"`)
	item(title=title.windows_powershell tip=tip_run_admin admin=has_admin image
		cmd-ps=`-noexit -command Set-Location -Path '@sel.dir'`)

	separator

	// Accesos directos con elevación garantizada (UAC)
	item(title=loc.tha_pwsh_admin admin=true image=icon.run_as_administrator
		cmd=tha_pwsh_admin
		args=`-NoExit -NoProfile -Command "Set-Location -LiteralPath '@str.replace(sel.dir, "'", "''")'"`)
	item(title=loc.tha_cmd_admin admin=true image=icon.run_as_administrator
		cmd='cmd.exe' args=`/k pushd "@sel.dir"`)
}

//----------------------- MENÚ PRINCIPAL DE THA -----------------------
// Siempre visible en archivos, carpetas, fondo de carpeta, escritorio y unidades.
// Conserva únicamente accesos rápidos esenciales: Modo Dios, Administrador de tareas,
// Sesión y energía y Aviso de UAC. El resto de ajustes está en TaraseoApp > THA.
menu(type='file|back|desktop|dir|drive' title=loc.tha image=icon.settings)
{
	// Accesos sin UAC (todo el flujo se ejecuta en PowerShell; el lanzador es Taraseo.exe):
	//  - Crear: se crea la tarea SinUAC_<programa> (RunLevel Highest) y TODOS los .lnk que abren
	//    el programa (Inicio de usuario y de todos los usuarios, escritorio de usuario y público,
	//    barra de tareas anclada, inicio rápido y Enviar a) pasan a ser "Taraseo.exe -run-uac <tarea>".
	//    Así el icono, el nombre y el anclaje se conservan y no hace falta wscript ni .vbs.
	//  - Registro: uac\<tarea>.json (Version 2) con la lista de .lnk, su destino, argumentos,
	//    directorio e icono originales, para restaurarlos todos al quitar el acceso.
	//  - Reparación: Taraseo.exe -uac-repair rehace los enlaces que una actualización regenere.
	//    Se lanza al abrir TaraseoApp (también al iniciar sesión con --background) y, elevado,
	//    con "Reaplicar accesos sin UAC" (-uac-repair:migrate, que además migra los .vbs antiguos).
	//  - Límite: solo cubre .lnk. Asociaciones de archivos, línea de comandos y otros lanzamientos
	//    siguen pidiendo UAC.
	$tha_uac_ask_title = 'Acceso sin aviso de UAC'
	$tha_uac_ask_prompt = "Se creará una tarea programada con privilegios máximos y se actualizarán los accesos directos de este programa (Inicio, escritorio, barra de tareas, inicio rápido y Enviar a) para abrirlo sin la ventana de UAC.\n\n" + loc.tha_uac_limit + "\n\n¿Deseas crear un punto de restauración del sistema antes de aplicarlo?"
	$tha_uac_ask_opts = ['Sí, crear punto de restauración y aplicar', 'No, aplicar sin punto de restauración']
	// Ruta de Taraseo.exe (lanzador), escapada para PowerShell.
	$tha_uac_lnc = str.replace(app.exe, "'", "''")

	// Punto de restauración (opcional) + confirmación en caso de fallo
	$tha_uac_point = `function New-TaraUacPoint{ Write-Host '============================================================' -ForegroundColor Cyan; Write-Host 'Creando punto de restauracion del sistema: Taraseo THA - acceso sin UAC...' -ForegroundColor Yellow; Write-Host 'Por favor, espera a que termine este proceso.' -ForegroundColor Gray; Write-Host '============================================================' -ForegroundColor Cyan; try{ New-Item -Path 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion\SystemRestore' -Force|Out-Null; New-ItemProperty -Path 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion\SystemRestore' -Name SystemRestorePointCreationFrequency -Value 0 -PropertyType DWord -Force|Out-Null; Enable-ComputerRestore -Drive ($env:SystemDrive + '\') -ErrorAction SilentlyContinue; Checkpoint-Computer -Description 'Taraseo THA: acceso sin UAC' -RestorePointType 'MODIFY_SETTINGS' -ErrorAction Stop; Write-Host 'Punto de restauracion creado correctamente.' -ForegroundColor Green; return $true }catch{ Write-Host ('AVISO: No se pudo crear el punto de restauracion: ' + $_.Exception.Message) -ForegroundColor Red; return $false } }; if(-not (New-TaraUacPoint)){ $tha_ans = Read-Host 'Escribe S para continuar bajo tu responsabilidad o pulsa Enter para cancelar'; if($tha_ans -notmatch '^[sS]$'){ Write-Host 'Operacion cancelada por seguridad.' -ForegroundColor Yellow; return } }; `

	// Funciones comunes de restauración (se anteponen a los comandos de quitar y ver).
	// Restaura cada .lnk del registro (o lo elimina si lo creó THA) y borra tarea y registro.
	// Los registros antiguos (sin Version) son de los .vbs: se restauran con el método anterior.
	$tha_uac_restore = `function Restore-TaraUac([string]$task){ $uacDir = Join-Path (Join-Path $env:APPDATA 'Taraseo') 'uac'; $mp = Join-Path $uacDir ($task + '.json'); $shr = New-Object -ComObject WScript.Shell; $n = 0; $miss = 0; Unregister-ScheduledTask -TaskName $task -Confirm:$false -ErrorAction SilentlyContinue; if(Test-Path -LiteralPath $mp){ $m = Get-Content -LiteralPath $mp -Raw -Encoding UTF8 | ConvertFrom-Json; if($m.Version -ge 2){ foreach($l in $m.Links){ $lp = [string]$l.LnkPath; if(-not $lp){ continue }; try{ if(-not $l.Existed){ if(Test-Path -LiteralPath $lp){ Remove-Item -LiteralPath $lp -Force; $n++ } } elseif(Test-Path -LiteralPath $lp){ $sc = $shr.CreateShortcut($lp); $sc.TargetPath = [string]$l.TargetPath; $sc.Arguments = [string]$l.Arguments; $sc.WorkingDirectory = [string]$l.WorkingDirectory; if([string]$l.IconLocation){ $sc.IconLocation = [string]$l.IconLocation }; $sc.Description = [string]$l.Description; $sc.Save(); $n++ } else { $miss++ } }catch{ $miss++ } } } else { if($m.MovedFrom -and $m.LnkPath -and (Test-Path -LiteralPath $m.LnkPath)){ Remove-Item -LiteralPath $m.LnkPath -Force } elseif($m.ReplacedExisting -and $m.LnkPath -and $m.Target){ $sc = $shr.CreateShortcut($m.LnkPath); $sc.TargetPath = [string]$m.Target; $sc.Arguments = [string]$m.Args; $sc.WorkingDirectory = [string]$m.WorkingDir; if($m.Icon){ $sc.IconLocation = [string]$m.Icon }; $sc.Description = ''; $sc.Save(); $n++ } elseif($m.LnkPath -and (Test-Path -LiteralPath $m.LnkPath)){ Remove-Item -LiteralPath $m.LnkPath -Force } }; if($m.MovedFrom -and $m.MovedTo -and (Test-Path -LiteralPath $m.MovedTo)){ Move-Item -LiteralPath $m.MovedTo -Destination $m.MovedFrom -Force; Write-Host ('Ejecutable restaurado en: ' + $m.MovedFrom) -ForegroundColor Cyan }; Remove-Item -LiteralPath $mp -Force }; $vbs = Join-Path $uacDir ($task + '.vbs'); if(Test-Path -LiteralPath $vbs){ Remove-Item -LiteralPath $vbs -Force }; Write-Host ('Tarea eliminada: ' + $task + ' (accesos restaurados: ' + $n + ')') -ForegroundColor Green; if($miss -gt 0){ Write-Host ('Accesos no restaurados (no existen o falta permiso de administrador): ' + $miss) -ForegroundColor Yellow } }; `

	// Creación de la tarea y de los accesos (todos los .lnk del programa)
	$tha_uac_create = `$src = '__EXE__'; $launcher = '__LAUNCHER__'; $target = $src; $targs = ''; $twd = ''; $ticon = ''; $oldTask = ''; $movedFrom = ''; $movedTo = ''; $lnkPath = ''; $uacDir = Join-Path (Join-Path $env:APPDATA 'Taraseo') 'uac'; $desk = [Environment]::GetFolderPath('Desktop'); $pubDesk = [Environment]::GetFolderPath('CommonDesktopDirectory'); $shx = New-Object -ComObject WScript.Shell; $isLnk = (([System.IO.Path]::GetExtension($src)).ToLower() -eq '.lnk') -and (Test-Path -LiteralPath $src); function New-TaraRec([string]$lp, [bool]$ex, [string]$tp, [string]$ar, [string]$wd, [string]$ic, [string]$ds){ $o = New-Object PSObject; Add-Member -InputObject $o -MemberType NoteProperty -Name LnkPath -Value $lp; Add-Member -InputObject $o -MemberType NoteProperty -Name Existed -Value $ex; Add-Member -InputObject $o -MemberType NoteProperty -Name TargetPath -Value $tp; Add-Member -InputObject $o -MemberType NoteProperty -Name Arguments -Value $ar; Add-Member -InputObject $o -MemberType NoteProperty -Name WorkingDirectory -Value $wd; Add-Member -InputObject $o -MemberType NoteProperty -Name IconLocation -Value $ic; Add-Member -InputObject $o -MemberType NoteProperty -Name Description -Value $ds; return $o }; if($isLnk){ Write-Host ('Acceso directo: ' + $src) -ForegroundColor Gray; $l0 = $shx.CreateShortcut($src); if(([string]$l0.Arguments) -match '-run-uac[: ]SinUAC_'){ Write-Host 'Este acceso directo ya usa el lanzador sin UAC.' -ForegroundColor Yellow; return }; if(([string]$l0.Arguments) -match '(SinUAC_[A-Za-z0-9_-]+)\.vbs'){ $oldTask = $Matches[1]; $ot = Get-ScheduledTask -TaskName $oldTask -ErrorAction SilentlyContinue; if($ot){ $oa = $ot.Actions | Select-Object -First 1; $target = [Environment]::ExpandEnvironmentVariables([string]$oa.Execute); $targs = [string]$oa.Arguments; $twd = [string]$oa.WorkingDirectory }; $mj = Join-Path $uacDir ($oldTask + '.json'); if(Test-Path -LiteralPath $mj){ $mo = Get-Content -LiteralPath $mj -Raw -Encoding UTF8 | ConvertFrom-Json; $ticon = [string]$mo.Icon } } else { for($i = 0; $i -lt 4; $i++){ if(([System.IO.Path]::GetExtension($target)).ToLower() -ne '.lnk'){ break }; if(-not (Test-Path -LiteralPath $target)){ break }; $l = $shx.CreateShortcut($target); if($i -eq 0){ $targs = [string]$l.Arguments; $twd = [string]$l.WorkingDirectory; $ticon = [string]$l.IconLocation }; $nt = [string]$l.TargetPath; if([string]::IsNullOrWhiteSpace($nt)){ break }; $target = [Environment]::ExpandEnvironmentVariables($nt) } }; $ticon = $ticon.Trim(); if($ticon.StartsWith(',')){ $ticon = '' }; $lnkPath = $src } else { if(-not (Test-Path -LiteralPath $target -PathType Leaf)){ Write-Host ('No se encontro el programa: ' + $src) -ForegroundColor Red; return }; $srcDir = ([System.IO.Path]::GetDirectoryName($target)).TrimEnd('\'); if($srcDir.Equals($desk.TrimEnd('\'), [System.StringComparison]::OrdinalIgnoreCase) -or ($pubDesk -and $srcDir.Equals($pubDesk.TrimEnd('\'), [System.StringComparison]::OrdinalIgnoreCase))){ $appsDir = Join-Path $uacDir 'apps'; New-Item -Path $appsDir -ItemType Directory -Force | Out-Null; $movedFrom = $target; $movedTo = Join-Path $appsDir ([System.IO.Path]::GetFileName($target)); Move-Item -LiteralPath $movedFrom -Destination $movedTo -Force; $target = $movedTo; $twd = $appsDir } }; if((([System.IO.Path]::GetExtension($target)).ToLower() -eq '.lnk') -or (-not (Test-Path -LiteralPath $target -PathType Leaf))){ Write-Host ('No se pudo resolver el destino del acceso directo: ' + $src) -ForegroundColor Red; Write-Host 'Comprueba que el acceso directo funcione antes de continuar.' -ForegroundColor Gray; return }; $base = [System.IO.Path]::GetFileNameWithoutExtension($target); $safe = ($base -replace '[^A-Za-z0-9_-]', '_'); if($safe.Length -gt 40){ $safe = $safe.Substring(0, 40) }; $existing = Get-ScheduledTask -TaskName 'SinUAC_*' -ErrorAction SilentlyContinue | Where-Object { ($_.Actions | Select-Object -First 1).Execute -eq $target } | Select-Object -First 1; if($null -ne $existing){ $taskName = $existing.TaskName; Write-Host ('Reutilizando tarea existente: ' + $taskName) -ForegroundColor Gray } else { $taskName = 'SinUAC_' + $safe; $n = 2; while($null -ne (Get-ScheduledTask -TaskName $taskName -ErrorAction SilentlyContinue)){ $taskName = 'SinUAC_' + $safe + '_' + $n; $n++ } }; $wd = if([string]::IsNullOrWhiteSpace($twd)){ [System.IO.Path]::GetDirectoryName($target) } else { $twd }; $iconVal = if([string]::IsNullOrWhiteSpace($ticon)){ $target + ',0' } else { $ticon }; $metaPath = Join-Path $uacDir ($taskName + '.json'); if(-not $isLnk){ $lnkPath = Join-Path $desk ($base + '.lnk'); if(Test-Path -LiteralPath $lnkPath){ $lnkPath = Join-Path $desk ($base + ' - ' + $taskName + '.lnk') } }; $prev = New-Object System.Collections.Hashtable ([System.StringComparer]::OrdinalIgnoreCase); if(Test-Path -LiteralPath $metaPath){ $pm = Get-Content -LiteralPath $metaPath -Raw -Encoding UTF8 | ConvertFrom-Json; if($pm.Version -ge 2){ foreach($pl in $pm.Links){ if($pl.LnkPath){ $prev[[string]$pl.LnkPath] = $pl } } } }; $rec = New-Object System.Collections.ArrayList; [void]$rec.Add([Environment]::GetFolderPath('StartMenu')); [void]$rec.Add([Environment]::GetFolderPath('CommonStartMenu')); $flat = New-Object System.Collections.ArrayList; [void]$flat.Add($desk); [void]$flat.Add($pubDesk); [void]$flat.Add((Join-Path $env:APPDATA 'Microsoft\Internet Explorer\Quick Launch\User Pinned\TaskBar')); [void]$flat.Add((Join-Path $env:APPDATA 'Microsoft\Internet Explorer\Quick Launch')); [void]$flat.Add((Join-Path $env:APPDATA 'Microsoft\Windows\SendTo')); $files = New-Object System.Collections.Hashtable ([System.StringComparer]::OrdinalIgnoreCase); foreach($d in $rec){ if($d -and (Test-Path -LiteralPath $d)){ foreach($f in (Get-ChildItem -LiteralPath $d -Filter '*.lnk' -File -Recurse -ErrorAction SilentlyContinue)){ $files[$f.FullName] = $true } } }; foreach($d in $flat){ if($d -and (Test-Path -LiteralPath $d)){ foreach($f in (Get-ChildItem -LiteralPath $d -Filter '*.lnk' -File -ErrorAction SilentlyContinue)){ $files[$f.FullName] = $true } } }; if($isLnk){ $files[$src] = $true }; $keys = New-Object System.Collections.ArrayList; foreach($k in $files.Keys){ [void]$keys.Add($k) }; $records = New-Object System.Collections.ArrayList; foreach($lp in $keys){ if(-not (Test-Path -LiteralPath $lp -PathType Leaf)){ continue }; $sc = $shx.CreateShortcut($lp); $ar = [string]$sc.Arguments; $tp = [Environment]::ExpandEnvironmentVariables([string]$sc.TargetPath); $isOurs = ($ar.Trim() -ieq ('-run-uac ' + $taskName)) -or ($ar.Trim() -ieq ('-run-uac:' + $taskName)); $isVbs = ($oldTask -ne '') -and $ar.Contains($oldTask + '.vbs'); $hit = $isOurs -or $isVbs -or ($lp -ieq $src) -or (($tp -eq $target) -and (-not ($ar -match '-run-uac[: ]'))); if(-not $hit){ continue }; if($prev.ContainsKey($lp)){ $rr = $prev[$lp] } elseif($isOurs -or $isVbs){ $rr = New-TaraRec $lp $true $target $targs $wd $iconVal '' } else { $rr = New-TaraRec $lp $true ([string]$sc.TargetPath) $ar ([string]$sc.WorkingDirectory) ([string]$sc.IconLocation) ([string]$sc.Description) }; [void]$records.Add($rr) }; if((-not $isLnk) -and ($records.Count -eq 0)){ [void]$records.Add((New-TaraRec $lnkPath $false '' '' '' '' '')) }; $seen = New-Object System.Collections.Hashtable ([System.StringComparer]::OrdinalIgnoreCase); foreach($r in $records){ $seen[[string]$r.LnkPath] = $true }; foreach($k in $prev.Keys){ if(-not $seen.ContainsKey($k)){ [void]$records.Add($prev[$k]) } }; try{ $act = if([string]::IsNullOrWhiteSpace($targs)){ New-ScheduledTaskAction -Execute $target -WorkingDirectory $wd } else { New-ScheduledTaskAction -Execute $target -Argument $targs -WorkingDirectory $wd }; $pri = New-ScheduledTaskPrincipal -UserId ([System.Security.Principal.WindowsIdentity]::GetCurrent().Name) -LogonType Interactive -RunLevel Highest; $cfg = New-ScheduledTaskSettingsSet -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries -MultipleInstances Parallel -ExecutionTimeLimit ([TimeSpan]::Zero); Register-ScheduledTask -TaskName $taskName -Action $act -Principal $pri -Settings $cfg -Force | Out-Null; New-Item -Path $uacDir -ItemType Directory -Force | Out-Null; $meta = New-Object PSObject; Add-Member -InputObject $meta -MemberType NoteProperty -Name Version -Value 2; Add-Member -InputObject $meta -MemberType NoteProperty -Name TaskName -Value $taskName; Add-Member -InputObject $meta -MemberType NoteProperty -Name Launcher -Value $launcher; Add-Member -InputObject $meta -MemberType NoteProperty -Name Target -Value $target; Add-Member -InputObject $meta -MemberType NoteProperty -Name Args -Value $targs; Add-Member -InputObject $meta -MemberType NoteProperty -Name WorkingDir -Value $wd; Add-Member -InputObject $meta -MemberType NoteProperty -Name Icon -Value $iconVal; Add-Member -InputObject $meta -MemberType NoteProperty -Name MovedFrom -Value $movedFrom; Add-Member -InputObject $meta -MemberType NoteProperty -Name MovedTo -Value $movedTo; Add-Member -InputObject $meta -MemberType NoteProperty -Name Links -Value $records; $meta | ConvertTo-Json -Depth 6 | Set-Content -LiteralPath $metaPath -Encoding UTF8 }catch{ Write-Host ('ERROR: ' + $_.Exception.Message) -ForegroundColor Red; return }; $ok = 0; $bad = 0; foreach($r in $records){ if($r.Existed -and (-not (Test-Path -LiteralPath ([string]$r.LnkPath) -PathType Leaf))){ continue }; try{ $ic = $iconVal; if($r.Existed -and ([string]$r.IconLocation)){ $ic = [string]$r.IconLocation }; $sc = $shx.CreateShortcut([string]$r.LnkPath); $sc.TargetPath = $launcher; $sc.Arguments = '-run-uac ' + $taskName; $sc.WorkingDirectory = [System.IO.Path]::GetDirectoryName($launcher); $sc.IconLocation = $ic; $sc.Description = 'Abre ' + $base + ' sin aviso de UAC'; $sc.Save(); $ok++ }catch{ $bad++ } }; Write-Host ''; Write-Host ('Programa: ' + $target) -ForegroundColor Gray; Write-Host ('` + loc.tha_uac_done + `' + ' ' + $ok) -ForegroundColor Green; if($bad -gt 0){ Write-Host '` + loc.tha_uac_partial + `' -ForegroundColor Yellow }; Write-Host '` + loc.tha_uac_scope + `' -ForegroundColor Gray; Write-Host '` + loc.tha_uac_revert + `' -ForegroundColor Gray; `

	// Ejecución inmediata con la tarea ya creada
	$tha_uac_run = `$src = '__EXE__'; $target = $src; $uacDir = Join-Path (Join-Path $env:APPDATA 'Taraseo') 'uac'; $t = $null; if((([System.IO.Path]::GetExtension($src)).ToLower() -eq '.lnk') -and (Test-Path -LiteralPath $src)){ $shx = New-Object -ComObject WScript.Shell; $l0 = $shx.CreateShortcut($src); if(([string]$l0.Arguments) -match 'SinUAC_[A-Za-z0-9_-]+'){ $t = Get-ScheduledTask -TaskName $Matches[0] -ErrorAction SilentlyContinue }; if($null -eq $t){ for($i = 0; $i -lt 4; $i++){ if(([System.IO.Path]::GetExtension($target)).ToLower() -ne '.lnk'){ break }; if(-not (Test-Path -LiteralPath $target)){ break }; $nt = [string]$shx.CreateShortcut($target).TargetPath; if([string]::IsNullOrWhiteSpace($nt)){ break }; $target = [Environment]::ExpandEnvironmentVariables($nt) } } }; if($null -eq $t){ $t = Get-ScheduledTask -TaskName 'SinUAC_*' -ErrorAction SilentlyContinue | Where-Object { $e = ($_.Actions | Select-Object -First 1).Execute; ($e -eq $target) -or ($e -eq $src) } | Select-Object -First 1 }; if($null -eq $t){ Write-Host 'Este programa todavia no tiene un acceso sin UAC. Crealo primero con la opcion anterior.' -ForegroundColor Yellow } else { Start-ScheduledTask -TaskName $t.TaskName; Write-Host ('Iniciado sin aviso de UAC: ' + $t.TaskName) -ForegroundColor Green }`

	// Eliminación de la tarea y restauración de TODOS sus accesos (registro uac\<tarea>.json)
	$tha_uac_remove = tha_uac_restore + `$src = '__EXE__'; $target = $src; $names = New-Object System.Collections.ArrayList; if((([System.IO.Path]::GetExtension($src)).ToLower() -eq '.lnk') -and (Test-Path -LiteralPath $src)){ $shx = New-Object -ComObject WScript.Shell; $l0 = $shx.CreateShortcut($src); if(([string]$l0.Arguments) -match 'SinUAC_[A-Za-z0-9_-]+'){ [void]$names.Add($Matches[0]) }; if($names.Count -eq 0){ for($i = 0; $i -lt 4; $i++){ if(([System.IO.Path]::GetExtension($target)).ToLower() -ne '.lnk'){ break }; if(-not (Test-Path -LiteralPath $target)){ break }; $nt = [string]$shx.CreateShortcut($target).TargetPath; if([string]::IsNullOrWhiteSpace($nt)){ break }; $target = [Environment]::ExpandEnvironmentVariables($nt) } } }; if($names.Count -eq 0){ foreach($t in (Get-ScheduledTask -TaskName 'SinUAC_*' -ErrorAction SilentlyContinue)){ $e = ($t.Actions | Select-Object -First 1).Execute; if(($e -eq $target) -or ($e -eq $src)){ [void]$names.Add($t.TaskName) } } }; if($names.Count -eq 0){ Write-Host '` + loc.tha_uac_none + `' -ForegroundColor Yellow; return }; foreach($n in $names){ Restore-TaraUac $n }; Write-Host '` + loc.tha_uac_removed + `' -ForegroundColor Cyan`

	// Reparación: aviso de UAC (gestión de accesos)
	menu(type='file' where=(str.end(sel.path, '.exe') or str.end(sel.path, '.lnk')) title='Aviso de UAC' image='@sel.path' sep='bottom')
	{
		item(title='Abrir siempre sin aviso de UAC (actualizar accesos directos)'
			image='@sel.path'
			cmd=if(input(tha_uac_ask_title, tha_uac_ask_prompt, '', tha_uac_ask_opts, 0),
				if(input.selected == 0,
					shell('powershell.exe', '-NoExit -NoProfile -Command "' + tha_uac_point + str.replace(str.replace(tha_uac_create, '__EXE__', str.replace(sel.path, "'", "''")), '__LAUNCHER__', tha_uac_lnc) + '"', 'runas', shell.normal),
					shell('powershell.exe', '-NoExit -NoProfile -Command "' + str.replace(str.replace(tha_uac_create, '__EXE__', str.replace(sel.path, "'", "''")), '__LAUNCHER__', tha_uac_lnc) + '"', 'runas', shell.normal))))

		item(title='Abrir ahora sin UAC (usar la tarea existente)'
			image='@sel.path'
			cmd=shell('powershell.exe', '-NoExit -NoProfile -Command "' + str.replace(tha_uac_run, '__EXE__', str.replace(sel.path, "'", "''")) + '"', 'open', shell.normal))

		separator

		item(title='Quitar el acceso sin UAC de este programa' admin=true
			image='@sel.path'
			cmd=shell('powershell.exe', '-NoExit -NoProfile -Command "' + str.replace(tha_uac_remove, '__EXE__', str.replace(sel.path, "'", "''")) + '"', 'runas', shell.normal))
	}

	//----------------------- ACCESOS DIRECTOS DEL SISTEMA -----------------------
	// Modo Dios: todas las tareas del Panel de control en una ventana
	item(title=loc.tools_god_mode image=icon.sys_god_mode
		cmd='explorer.exe' args='shell:::{ED7BA470-8E54-465E-825C-99712043E01C}')

	item(title=loc.tha_task_manager image=icon.task_manager
		cmd='taskmgr.exe')

	//----------------------- SESIÓN Y ENERGÍA -----------------------
	menu(title=loc.tha_session_power image=icon.sys_power)
	{
		item(title=loc.tools_lock image=icon.sys_lock
			cmd='rundll32.exe' args='user32.dll,LockWorkStation')

		// Nota: SetSuspendState hiberna en lugar de suspender si la hibernación está activa.
		item(title=loc.tools_sleep image=icon.sys_sleep
			cmd='rundll32.exe' args='powrprof.dll,SetSuspendState 0,1,0')

		separator

		item(title=loc.tools_sign_out image=icon.sys_sign_out
			cmd=if(msg(loc.tools_confirm_sign_out, app.name, msg.yesno | msg.warning | msg.defbutton2) == msg.idyes,
				shell('shutdown.exe', '/l', 'open')))

		item(title=loc.tools_restart image=icon.sys_restart
			cmd=if(msg(loc.tools_confirm_restart, app.name, msg.yesno | msg.warning | msg.defbutton2) == msg.idyes,
				shell('shutdown.exe', '/r /t 0', 'open')))

		item(title=loc.tools_shut_down image=icon.sys_power
			cmd=if(msg(loc.tools_confirm_shut_down, app.name, msg.yesno | msg.warning | msg.defbutton2) == msg.idyes,
				shell('shutdown.exe', '/s /t 0', 'open')))
	}

	separator

	//----------------------- AVISO DE UAC: GESTIÓN DE ACCESOS -----------------------
	// La creación se hace desde el menú contextual de cualquier .exe o .lnk (clic derecho > THA > Aviso de UAC).
	menu(title='Aviso de UAC (abrir programas sin confirmación)' image=icon.run_as_administrator)
	{
		item(title='Abrir Programador de tareas' image=icon.task_manager
			cmd='taskschd.msc')

		item(title='Ver o eliminar accesos sin UAC existentes' admin=true
			cmd=shell('powershell.exe', '-NoExit -NoProfile -Command "' + tha_uac_restore + `function New-TaraObj([object[]]$Pairs){$o=New-Object PSObject;for($i=0;$i -lt $Pairs.Length;$i+=2){Add-Member -InputObject $o -MemberType NoteProperty -Name $Pairs[$i] -Value $Pairs[$i+1]};return $o}; $uacDir = Join-Path (Join-Path $env:APPDATA 'Taraseo') 'uac'; $tasks = Get-ScheduledTask -TaskName 'SinUAC_*' -ErrorAction SilentlyContinue; if(-not $tasks){ Write-Host 'Todavia no hay accesos sin UAC creados.' -ForegroundColor Yellow; Write-Host 'Clic derecho en un .exe o .lnk > THA > Aviso de UAC > Abrir siempre sin aviso de UAC.' -ForegroundColor Gray; return }; $rows = New-Object System.Collections.ArrayList; foreach($t in $tasks){ $a = $t.Actions | Select-Object -First 1; $cnt = 1; $cm = Join-Path $uacDir ($t.TaskName + '.json'); if(Test-Path -LiteralPath $cm){ $cj = Get-Content -LiteralPath $cm -Raw -Encoding UTF8 | ConvertFrom-Json; if($cj.Version -ge 2){ $cnt = $cj.Links.Count } }; [void]$rows.Add((New-TaraObj ('Tarea', $t.TaskName, 'Programa', $a.Execute, 'Accesos', $cnt))) }; $sel = $rows | Out-GridView -Title 'Accesos sin UAC creados (Ctrl para varios)' -PassThru; if(-not $sel){ Write-Host 'No se selecciono nada.' -ForegroundColor Yellow; return }; foreach($r in $sel){ Restore-TaraUac $r.Tarea }; Write-Host 'Accesos eliminados. Si algun acceso directo sigue visible, actualiza el escritorio (F5).' -ForegroundColor Cyan` + '"', 'runas', shell.normal))

		item(title=loc.tha_uac_reapply admin=true image=icon.run_as_administrator
			cmd=shell(app.exe, '-uac-repair:migrate', 'runas', shell.normal))

		separator

		item(title='Sugerencia: clic derecho en un .exe o .lnk > THA > Aviso de UAC')

		item(title=loc.tha_uac_limit)
	}
}
