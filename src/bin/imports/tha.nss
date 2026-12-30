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
	$tha_uac_ask_title = 'Acceso sin aviso de UAC'
	$tha_uac_ask_prompt = "Se creará una tarea programada con privilegios máximos y se actualizará el acceso directo para abrir este programa sin la ventana de UAC.\n\n¿Deseas crear un punto de restauración del sistema antes de aplicarlo?"
	$tha_uac_ask_opts = ['Sí, crear punto de restauración y aplicar', 'No, aplicar sin punto de restauración']

	// Punto de restauración (opcional) + confirmación en caso de fallo
	$tha_uac_point = `function New-TaraUacPoint{ Write-Host '============================================================' -ForegroundColor Cyan; Write-Host 'Creando punto de restauracion del sistema: Taraseo THA - acceso sin UAC...' -ForegroundColor Yellow; Write-Host 'Por favor, espera a que termine este proceso.' -ForegroundColor Gray; Write-Host '============================================================' -ForegroundColor Cyan; try{ New-Item -Path 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion\SystemRestore' -Force|Out-Null; New-ItemProperty -Path 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion\SystemRestore' -Name SystemRestorePointCreationFrequency -Value 0 -PropertyType DWord -Force|Out-Null; Enable-ComputerRestore -Drive ($env:SystemDrive + '\') -ErrorAction SilentlyContinue; Checkpoint-Computer -Description 'Taraseo THA: acceso sin UAC' -RestorePointType 'MODIFY_SETTINGS' -ErrorAction Stop; Write-Host 'Punto de restauracion creado correctamente.' -ForegroundColor Green; return $true }catch{ Write-Host ('AVISO: No se pudo crear el punto de restauracion: ' + $_.Exception.Message) -ForegroundColor Red; return $false } }; if(-not (New-TaraUacPoint)){ $tha_ans = Read-Host 'Escribe S para continuar bajo tu responsabilidad o pulsa Enter para cancelar'; if($tha_ans -notmatch '^[sS]$'){ Write-Host 'Operacion cancelada por seguridad.' -ForegroundColor Yellow; return } }; `

	// Creación de la tarea, del lanzador oculto y sustitución del acceso directo (siempre 1 único ícono)
	$tha_uac_create = `$src = '__EXE__'; $q = [char]34; $target = $src; $targs = ''; $twd = ''; $ticon = ''; $isLnk = (([System.IO.Path]::GetExtension($src)).ToLower() -eq '.lnk') -and (Test-Path -LiteralPath $src); $uacDir = Join-Path (Join-Path $env:APPDATA 'Taraseo') 'uac'; $desk = [Environment]::GetFolderPath('Desktop'); $pubDesk = [Environment]::GetFolderPath('CommonDesktopDirectory'); if($isLnk){ Write-Host ('Acceso directo: ' + $src) -ForegroundColor Gray; $shx = New-Object -ComObject WScript.Shell; $l0 = $shx.CreateShortcut($src); if(([System.IO.Path]::GetFileName([string]$l0.TargetPath)).ToLower() -eq 'wscript.exe' -and ([string]$l0.Arguments) -match 'SinUAC_'){ Write-Host 'Este acceso directo ya esta configurado para abrirse sin aviso de UAC.' -ForegroundColor Yellow; return }; for($i = 0; $i -lt 4; $i++){ if(([System.IO.Path]::GetExtension($target)).ToLower() -ne '.lnk'){ break }; if(-not (Test-Path -LiteralPath $target)){ break }; $l = $shx.CreateShortcut($target); if($i -eq 0){ $targs = [string]$l.Arguments; $twd = [string]$l.WorkingDirectory; $ticon = [string]$l.IconLocation }; $nt = [string]$l.TargetPath; if([string]::IsNullOrWhiteSpace($nt)){ break }; $target = [Environment]::ExpandEnvironmentVariables($nt) } }; $ticon = $ticon.Trim(); if($ticon.StartsWith(',')){ $ticon = '' }; if(-not (Test-Path -LiteralPath $target -PathType Leaf)){ Write-Host ('No se pudo resolver el destino del acceso directo: ' + $src) -ForegroundColor Red; Write-Host 'Comprueba que el acceso directo funcione antes de continuar.' -ForegroundColor Gray; return }; $base = [System.IO.Path]::GetFileNameWithoutExtension($target); $safe = ($base -replace '[^A-Za-z0-9._-]', '_'); if($safe.Length -gt 40){ $safe = $safe.Substring(0, 40) }; $movedFrom = ''; $movedTo = ''; $hadOriginal = $isLnk; $lnkPath = ''; if($isLnk){ $lnkPath = $src } else { $srcDir = ([System.IO.Path]::GetDirectoryName($target)).TrimEnd('\'); if($srcDir.Equals($desk.TrimEnd('\'), [System.StringComparison]::OrdinalIgnoreCase) -or ($pubDesk -and $srcDir.Equals($pubDesk.TrimEnd('\'), [System.StringComparison]::OrdinalIgnoreCase))){ $appsDir = Join-Path $uacDir 'apps'; New-Item -Path $appsDir -ItemType Directory -Force | Out-Null; $movedFrom = $target; $movedTo = Join-Path $appsDir ([System.IO.Path]::GetFileName($target)); Move-Item -LiteralPath $movedFrom -Destination $movedTo -Force; $target = $movedTo; $twd = $appsDir; $lnkPath = Join-Path $desk ($base + '.lnk') } else { $shf = New-Object -ComObject WScript.Shell; foreach($d in ($desk, $pubDesk)){ if($d -and (Test-Path -LiteralPath $d)){ foreach($f in (Get-ChildItem -LiteralPath $d -Filter '*.lnk' -ErrorAction SilentlyContinue)){ $lt = [Environment]::ExpandEnvironmentVariables([string]$shf.CreateShortcut($f.FullName).TargetPath); if($lt.Equals($target, [System.StringComparison]::OrdinalIgnoreCase)){ $lnkPath = $f.FullName; $hadOriginal = $true; break } } }; if($lnkPath){ break } }; if(-not $lnkPath){ $lnkPath = Join-Path $desk ($base + '.lnk') } } }; $existing = Get-ScheduledTask -TaskName 'SinUAC_*' -ErrorAction SilentlyContinue | Where-Object { ($_.Actions | Select-Object -First 1).Execute -eq $target } | Select-Object -First 1; $taskName = $null; if($null -ne $existing){ $taskName = $existing.TaskName; Write-Host ('Reutilizando tarea existente: ' + $taskName) -ForegroundColor Gray } else { $taskName = 'SinUAC_' + $safe; $n = 2; while($null -ne (Get-ScheduledTask -TaskName $taskName -ErrorAction SilentlyContinue)){ $taskName = 'SinUAC_' + $safe + '_' + $n; $n++ } }; $wd = if([string]::IsNullOrWhiteSpace($twd)){ [System.IO.Path]::GetDirectoryName($target) } else { $twd }; $vbsPath = Join-Path $uacDir ($taskName + '.vbs'); $metaPath = Join-Path $uacDir ($taskName + '.json'); Write-Host ('Programa: ' + $target) -ForegroundColor Gray; Write-Host ('Creando tarea programada con privilegios maximos: ' + $taskName + '...') -ForegroundColor Cyan; try{ $act = if([string]::IsNullOrWhiteSpace($targs)){ New-ScheduledTaskAction -Execute $target -WorkingDirectory $wd } else { New-ScheduledTaskAction -Execute $target -Argument $targs -WorkingDirectory $wd }; $pri = New-ScheduledTaskPrincipal -UserId ([System.Security.Principal.WindowsIdentity]::GetCurrent().Name) -LogonType Interactive -RunLevel Highest; $cfg = New-ScheduledTaskSettingsSet -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries -MultipleInstances Parallel -ExecutionTimeLimit ([TimeSpan]::Zero); Register-ScheduledTask -TaskName $taskName -Action $act -Principal $pri -Settings $cfg -Force | Out-Null; New-Item -Path $uacDir -ItemType Directory -Force | Out-Null; $vbs = 'CreateObject(' + $q + 'WScript.Shell' + $q + ').Run ' + $q + 'schtasks /run /tn ' + $q + $q + $taskName + $q + $q + $q + ', 0, False'; Set-Content -LiteralPath $vbsPath -Value $vbs -Encoding ASCII; $iconVal = if([string]::IsNullOrWhiteSpace($ticon)){ $target + ',0' } else { $ticon }; $meta = New-Object PSObject; Add-Member -InputObject $meta -MemberType NoteProperty -Name TaskName -Value $taskName; Add-Member -InputObject $meta -MemberType NoteProperty -Name LnkPath -Value $lnkPath; Add-Member -InputObject $meta -MemberType NoteProperty -Name Target -Value $target; Add-Member -InputObject $meta -MemberType NoteProperty -Name Args -Value $targs; Add-Member -InputObject $meta -MemberType NoteProperty -Name WorkingDir -Value $wd; Add-Member -InputObject $meta -MemberType NoteProperty -Name Icon -Value $iconVal; Add-Member -InputObject $meta -MemberType NoteProperty -Name ReplacedExisting -Value $hadOriginal; Add-Member -InputObject $meta -MemberType NoteProperty -Name MovedFrom -Value $movedFrom; Add-Member -InputObject $meta -MemberType NoteProperty -Name MovedTo -Value $movedTo; $meta | ConvertTo-Json | Set-Content -LiteralPath $metaPath -Encoding UTF8; $sh = New-Object -ComObject WScript.Shell; $sc = $sh.CreateShortcut($lnkPath); $sc.TargetPath = Join-Path (Join-Path $env:SystemRoot 'System32') 'wscript.exe'; $sc.Arguments = $q + $vbsPath + $q; $sc.WorkingDirectory = $wd; $sc.IconLocation = $iconVal; $sc.Description = 'Abre ' + $base + ' sin aviso de UAC'; $sc.Save() }catch{ Write-Host ('ERROR: ' + $_.Exception.Message) -ForegroundColor Red; return }; Write-Host ''; Write-Host 'Acceso configurado correctamente (icono unico). Ya puedes cerrar esta ventana.' -ForegroundColor Green; Write-Host ('Acceso directo: ' + $lnkPath) -ForegroundColor Cyan; Write-Host 'Para revertirlo: clic derecho en el acceso directo > THA > Aviso de UAC > Quitar el acceso sin UAC.' -ForegroundColor Gray; `

	// Ejecución inmediata con la tarea ya creada
	$tha_uac_run = `$src = '__EXE__'; $target = $src; $uacDir = Join-Path (Join-Path $env:APPDATA 'Taraseo') 'uac'; $t = $null; if((([System.IO.Path]::GetExtension($src)).ToLower() -eq '.lnk') -and (Test-Path -LiteralPath $src)){ $shx = New-Object -ComObject WScript.Shell; $l0 = $shx.CreateShortcut($src); if(([string]$l0.Arguments) -match '(SinUAC_[^\\.\x22]+)\.vbs'){ $t = Get-ScheduledTask -TaskName $Matches[1] -ErrorAction SilentlyContinue }; if($null -eq $t){ for($i = 0; $i -lt 4; $i++){ if(([System.IO.Path]::GetExtension($target)).ToLower() -ne '.lnk'){ break }; if(-not (Test-Path -LiteralPath $target)){ break }; $nt = [string]$shx.CreateShortcut($target).TargetPath; if([string]::IsNullOrWhiteSpace($nt)){ break }; $target = [Environment]::ExpandEnvironmentVariables($nt) } } }; if($null -eq $t){ $t = Get-ScheduledTask -TaskName 'SinUAC_*' -ErrorAction SilentlyContinue | Where-Object { $e = ($_.Actions | Select-Object -First 1).Execute; ($e -eq $target) -or ($e -eq $src) } | Select-Object -First 1 }; if($null -eq $t){ Write-Host 'Este programa todavia no tiene un acceso sin UAC. Crealo primero con la opcion anterior.' -ForegroundColor Yellow } else { Start-ScheduledTask -TaskName $t.TaskName; Write-Host ('Iniciado sin aviso de UAC: ' + $t.TaskName) -ForegroundColor Green }`

	// Eliminación de la tarea y restauración del acceso directo o ejecutable original
	$tha_uac_remove = `$src = '__EXE__'; $target = $src; $uacDir = Join-Path (Join-Path $env:APPDATA 'Taraseo') 'uac'; $tasks = $null; if((([System.IO.Path]::GetExtension($src)).ToLower() -eq '.lnk') -and (Test-Path -LiteralPath $src)){ $shx = New-Object -ComObject WScript.Shell; $l0 = $shx.CreateShortcut($src); if(([string]$l0.Arguments) -match '(SinUAC_[^\\.\x22]+)\.vbs'){ $tasks = Get-ScheduledTask -TaskName $Matches[1] -ErrorAction SilentlyContinue }; if(-not $tasks){ for($i = 0; $i -lt 4; $i++){ if(([System.IO.Path]::GetExtension($target)).ToLower() -ne '.lnk'){ break }; if(-not (Test-Path -LiteralPath $target)){ break }; $nt = [string]$shx.CreateShortcut($target).TargetPath; if([string]::IsNullOrWhiteSpace($nt)){ break }; $target = [Environment]::ExpandEnvironmentVariables($nt) } } }; if(-not $tasks){ $tasks = Get-ScheduledTask -TaskName 'SinUAC_*' -ErrorAction SilentlyContinue | Where-Object { $e = ($_.Actions | Select-Object -First 1).Execute; ($e -eq $target) -or ($e -eq $src) } }; if(-not $tasks){ Write-Host 'Este programa no tiene accesos sin UAC creados.' -ForegroundColor Yellow; return }; $sh = New-Object -ComObject WScript.Shell; foreach($t in $tasks){ Unregister-ScheduledTask -TaskName $t.TaskName -Confirm:$false -ErrorAction SilentlyContinue; $metaPath = Join-Path $uacDir ($t.TaskName + '.json'); if(Test-Path -LiteralPath $metaPath){ $m = Get-Content -LiteralPath $metaPath -Raw -Encoding UTF8 | ConvertFrom-Json; if($m.MovedFrom -and $m.MovedTo -and (Test-Path -LiteralPath $m.MovedTo)){ if($m.LnkPath -and (Test-Path -LiteralPath $m.LnkPath)){ Remove-Item -LiteralPath $m.LnkPath -Force }; Move-Item -LiteralPath $m.MovedTo -Destination $m.MovedFrom -Force; Write-Host ('Ejecutable restaurado en: ' + $m.MovedFrom) -ForegroundColor Cyan } elseif($m.ReplacedExisting -and $m.LnkPath -and $m.Target){ $sc = $sh.CreateShortcut($m.LnkPath); $sc.TargetPath = $m.Target; $sc.Arguments = [string]$m.Args; $sc.WorkingDirectory = [string]$m.WorkingDir; if($m.Icon){ $sc.IconLocation = [string]$m.Icon }; $sc.Description = ''; $sc.Save(); Write-Host ('Acceso directo restaurado: ' + $m.LnkPath) -ForegroundColor Cyan } elseif($m.LnkPath -and (Test-Path -LiteralPath $m.LnkPath)){ Remove-Item -LiteralPath $m.LnkPath -Force }; Remove-Item -LiteralPath $metaPath -Force }; $vbs = Join-Path $uacDir ($t.TaskName + '.vbs'); if(Test-Path -LiteralPath $vbs){ Remove-Item -LiteralPath $vbs -Force }; Write-Host ('Eliminado: ' + $t.TaskName) -ForegroundColor Green }; Write-Host 'Acceso sin UAC eliminado. Si el icono no cambia al instante, actualiza el escritorio (F5).' -ForegroundColor Cyan`

	menu(type='file' where=(str.end(sel.path, '.exe') or str.end(sel.path, '.lnk')) title='Aviso de UAC' image='@sel.path' sep='bottom')
	{
		item(title='Abrir siempre sin aviso de UAC (actualizar acceso directo)'
			image='@sel.path'
			cmd=if(input(tha_uac_ask_title, tha_uac_ask_prompt, '', tha_uac_ask_opts, 0),
				if(input.selected == 0,
					shell('powershell.exe', '-NoExit -NoProfile -Command "' + tha_uac_point + str.replace(tha_uac_create, '__EXE__', str.replace(sel.path, "'", "''")) + '"', 'runas', shell.normal),
					shell('powershell.exe', '-NoExit -NoProfile -Command "' + str.replace(tha_uac_create, '__EXE__', str.replace(sel.path, "'", "''")) + '"', 'runas', shell.normal))))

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
			cmd=shell('powershell.exe', '-NoExit -NoProfile -Command "' + `function New-TaraObj([object[]]$Pairs){$o=New-Object PSObject;for($i=0;$i -lt $Pairs.Length;$i+=2){Add-Member -InputObject $o -MemberType NoteProperty -Name $Pairs[$i] -Value $Pairs[$i+1]};return $o}; $tasks = Get-ScheduledTask -TaskName 'SinUAC_*' -ErrorAction SilentlyContinue; if(-not $tasks){ Write-Host 'Todavia no hay accesos sin UAC creados.' -ForegroundColor Yellow; Write-Host 'Clic derecho en un .exe o .lnk > THA > Aviso de UAC > Abrir siempre sin aviso de UAC.' -ForegroundColor Gray; return }; $rows = $tasks | ForEach-Object { $a = $_.Actions | Select-Object -First 1; New-TaraObj ('Tarea', $_.TaskName, 'Programa', $a.Execute) }; $sel = $rows | Out-GridView -Title 'Accesos sin UAC creados (Ctrl para varios)' -PassThru; if(-not $sel){ Write-Host 'No se selecciono nada.' -ForegroundColor Yellow; return }; $uacDir = Join-Path (Join-Path $env:APPDATA 'Taraseo') 'uac'; $desk = [Environment]::GetFolderPath('Desktop'); foreach($r in $sel){ Unregister-ScheduledTask -TaskName $r.Tarea -Confirm:$false -ErrorAction SilentlyContinue; if($r.Programa){ $lnk = Join-Path $desk ('SinUAC - ' + [System.IO.Path]::GetFileNameWithoutExtension($r.Programa) + '.lnk'); if(Test-Path -LiteralPath $lnk){ Remove-Item -LiteralPath $lnk -Force } }; $metaPath = Join-Path $uacDir ($r.Tarea + '.json'); if(Test-Path -LiteralPath $metaPath){ Remove-Item -LiteralPath $metaPath -Force }; $vbs = Join-Path $uacDir ($r.Tarea + '.vbs'); if(Test-Path -LiteralPath $vbs){ Remove-Item -LiteralPath $vbs -Force }; Write-Host ('Eliminado: ' + $r.Tarea) -ForegroundColor Green }; Write-Host 'Accesos eliminados. Si algun acceso directo sigue visible, actualiza el escritorio (F5).' -ForegroundColor Cyan` + '"', 'runas', shell.normal))

		separator

		item(title='Sugerencia: clic derecho en un .exe o .lnk > THA > Aviso de UAC')
	}
}
