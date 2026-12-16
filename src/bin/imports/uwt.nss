/*
	UWT: herramientas de administración del sistema.

	Sección de Taraseo con accesos rápidos ajustables. Se importa desde taraseo.nss.
	Para quitar un acceso, borra o comenta su línea `item`; para quitar toda la
	sección, comenta `import 'imports/uwt.nss'` en taraseo.nss.

	Los títulos salen de imports/lang/*.nss (claves loc.uwt_*).
*/

// Escritorio y fondo de carpeta.
menu(type='back|desktop' title=loc.uwt image=icon.settings)
{
	// Modo Dios: todas las tareas del Panel de control en una ventana
	item(title=loc.tools_god_mode image=icon.sys_god_mode
		cmd='explorer.exe' args='shell:::{ED7BA470-8E54-465E-825C-99712043E01C}')

	separator

	item(title=loc.uwt_task_manager image=icon.task_manager
		cmd='taskmgr.exe')

	// Pide elevación (UAC)
	item(title=loc.uwt_regedit admin=true image=icon.settings
		cmd='regedit.exe')

	item(title=loc.uwt_disk_cleanup image=icon.settings
		cmd='cleanmgr.exe')

	separator

	// Consola en esta carpeta como administrador. PowerShell 7 (pwsh) si existe;
	// si no, Windows PowerShell 5.1.
	$uwt_prog64 = sys.var('ProgramW6432')
	$uwt_pwsh_msi = if(length(uwt_prog64) > 0, uwt_prog64, sys.prog) + '\PowerShell\7\pwsh.exe'
	$uwt_pwsh_store = user.localappdata + '\Microsoft\WindowsApps\pwsh.exe'
	$uwt_pwsh = if(path.exists(uwt_pwsh_msi), uwt_pwsh_msi, if(package.exists("Microsoft.PowerShell_") and path.exists(uwt_pwsh_store), uwt_pwsh_store, 'powershell.exe'))
	item(title=loc.uwt_pwsh_admin admin=true image=icon.run_as_administrator
		cmd=uwt_pwsh
		args='-NoExit -NoProfile')

	item(title=loc.uwt_cmd_admin admin=true image=icon.run_as_administrator
		cmd='cmd.exe' args='/k')
}
