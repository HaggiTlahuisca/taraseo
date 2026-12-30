/*
	Menú contextual de la barra de tareas.

	Personaliza el menú que aparece al hacer clic derecho sobre la barra de tareas
	de Windows: accesos a la configuración y administrador de Taraseo (con Mayús o
	clic izquierdo), lanzador rápido de aplicaciones, organización de ventanas,
	mostrar escritorio y reinicio del Explorador de archivos.
*/

menu(type="taskbar" vis=key.shift() or key.lbutton() pos=0 title=app.name image='@app.exe')
{
	item(title=loc.taskbar_config image=\uE10A cmd='"@app.cfg"')
	item(title=loc.taskbar_manager image=\uE0F3 admin cmd='"@app.exe"')
	item(title=loc.taskbar_directory image=\uE0E8 cmd='"@app.dir"')
	item(title=loc.taskbar_version+"\t"+@app.ver vis=label col=1)
}
// La lista de aplicaciones configurada en TaraseoApp se guarda en
// imports\settings-app-taskbar.nss. Si ese archivo existe, se muestra su lista
// en lugar de los accesos predeterminados de abajo.
$taskbar_apps = path.location(app.cfg) + '\imports\settings-app-taskbar.nss'

menu(where=@(this.count == 0) type="taskbar" image=icon.settings expanded=true)
{
	menu(title=loc.apps image=\uE254)
	{
		import taskbar_apps
		item(where=!path.exists(taskbar_apps) title=loc.paint image=\uE116 cmd='mspaint')
		item(where=!path.exists(taskbar_apps) and path.exists(sys.prog32 + '\Microsoft\Edge\Application\msedge.exe') title=loc.edge image cmd='@sys.prog32\Microsoft\Edge\Application\msedge.exe')
		item(where=!path.exists(taskbar_apps) title=loc.calculator image=\ue1e7 cmd='calc.exe')
	}
	menu(title=loc.windows image=\uE1FB)
	{
		item(title=loc.cascade_windows cmd=command.cascade_windows)
		item(title=loc.Show_windows_stacked cmd=command.Show_windows_stacked)
		item(title=loc.Show_windows_side_by_side cmd=command.Show_windows_side_by_side)
		sep
		item(title=loc.minimize_all_windows cmd=command.minimize_all_windows)
		item(title=loc.restore_all_windows cmd=command.restore_all_windows)
	}
	item(title=title.desktop image=icon.desktop cmd=command.toggle_desktop)
	item(title=loc.task_manager sep=before image=icon.task_manager cmd='taskmgr.exe')
	item(title=loc.tools_restart_explorer sep=before image=icon.refresh cmd=command.restart_explorer)
}
