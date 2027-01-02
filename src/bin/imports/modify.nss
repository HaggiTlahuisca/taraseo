/*
	Reglas de modificación de elementos nativos de Windows.

	Perfil predeterminado («Taraseo unificado»): oculta opciones nativas poco
	usadas o duplicadas por las funciones propias de Taraseo (terminales
	nativos, opciones de la barra de tareas, selección, opciones de carpeta,
	personalización y accesos del sistema) para que solo permanezcan las
	versiones unificadas de Taraseo. Conserva y posiciona «Vaciar la papelera
	de reciclaje» en el ícono de la Papelera y organiza entradas nativas
	secundarias en Anclar/Desanclar, Gestión de archivos y Más opciones.

	Personalización reversible (definir antes de importar este archivo en
	taraseo.nss):
	  - $taraseo_keep_native = 1  -> modo «Conservar entradas de Windows y
	    terceros»: desactiva el ocultamiento y el reacomodo de este archivo.
	  - $taraseo_never_hide = "Mi herramienta" -> texto que nunca se oculta
	    ni se mueve (Quick Share y Nearby Share quedan protegidos siempre).

	Protección de terceros: las reglas por coincidencia de texto se limitan a
	entradas conocidas de consolas de Windows y excluyen siempre los elementos
	de terceros protegidos (como «Enviar con Quick Share»).
*/

// Ocultar «Abrir» y «Abrir con» nativos de Windows (sustituidos por el submenú en lista «Abrir con» de Taraseo)
modify(mode=mode.multiple
	where=!taraseo_keep_native && !str.contains(this.name, "quick share") && !str.contains(this.name, "nearby share") && (str.empty(taraseo_never_hide) || !str.contains(this.name, taraseo_never_hide)) && this.id(id.open, id.open_with)
	vis=vis.remove)

// Quitar elementos nativos poco usados
modify(mode=mode.multiple
	where=!taraseo_keep_native && !str.contains(this.name, "quick share") && !str.contains(this.name, "nearby share") && (str.empty(taraseo_never_hide) || !str.contains(this.name, taraseo_never_hide)) && this.id(id.restore_previous_versions,id.cast_to_device)
	vis=vis.remove)

// Ocultar terminales/consolas nativos de Windows (sustituidos por la Terminal unificada en el menú principal).
// Las coincidencias por texto excluyen elementos protegidos de terceros.
modify(mode=mode.multiple
	where=!taraseo_keep_native && !str.contains(this.name, "quick share") && !str.contains(this.name, "nearby share") && (str.empty(taraseo_never_hide) || !str.contains(this.name, taraseo_never_hide)) && (this.id(
		id.open_command_prompt,
		id.open_command_window_here,
		id.open_powershell_window_here,
		id.open_windows_powershell,
		id.terminal,
		id.windows_terminal
	) || (this.id == 0 && (
		  str.contains(this.name, "windows terminal")
	   || str.contains(this.name, "open in terminal")
	   || str.contains(this.name, "abrir en terminal")
	   || str.contains(this.name, "powershell")
	   || str.contains(this.name, "command prompt")
	   || str.contains(this.name, "símbolo del sistema")
	   || str.contains(this.name, "linux shell")
	   || str.contains(this.name, "shell de linux")
	)))
	vis=vis.remove)

// Ocultar opciones nativas de la barra de tareas duplicadas por taskbar.nss, goto.nss y tha.nss
modify(type="taskbar"
	where=!taraseo_keep_native && (str.empty(taraseo_never_hide) || !str.contains(this.name, taraseo_never_hide)) && this.id(
		id.task_manager,
		id.taskbar_settings,
		id.cascade_windows,
		id.show_windows_stacked,
		id.show_windows_side_by_side,
		id.show_the_desktop,
		id.minimize_all_windows,
		id.restore_all_windows,
		id.exit_explorer
	)
	vis=vis.remove)

// Ocultar otras entradas nativas de Windows que Taraseo ya integra en file-manage.nss, goto.nss y tha.nss
modify(mode=mode.multiple
	where=!taraseo_keep_native && !str.contains(this.name, "quick share") && !str.contains(this.name, "nearby share") && (str.empty(taraseo_never_hide) || !str.contains(this.name, taraseo_never_hide)) && this.id(
		id.folder_options,
		id.file_explorer_options,
		id.select_all,
		id.select_none,
		id.invert_selection,
		id.personalize,
		id.show_file_extensions,
		id.show_hidden_files,
		id.control_panel,
		id.all_control_panel_items,
		id.settings,
		id.run,
		id.cleanup,
		id.sign_out,
		id.shut_down,
		id.restart
	)
	vis=vis.remove)

// Unifica «Vaciar la papelera de reciclaje» en el menú de la Papelera del escritorio
modify(type="recyclebin" where=!taraseo_keep_native && window.is_desktop and this.id==id.empty_recycle_bin pos=1 sep)

// Los menús destino usan las mismas claves traducidas (loc.*, title.*) para
// seguir encontrando el submenú correcto en cualquier idioma.
modify(where=!taraseo_keep_native && !str.contains(this.name, "quick share") && !str.contains(this.name, "nearby share") && (str.empty(taraseo_never_hide) || !str.contains(this.name, taraseo_never_hide)) && this.id(id.unpin_from_start,id.unpin_from_taskbar,id.unpin_from_quick_access,id.unpin_from_start_menu)
	pos="bottom" menu=loc.pin_unpin)
modify(where=!taraseo_keep_native && !str.contains(this.name, "quick share") && !str.contains(this.name, "nearby share") && (str.empty(taraseo_never_hide) || !str.contains(this.name, taraseo_never_hide)) && this.id(id.pin_to_start,id.pin_to_taskbar,id.pin_to_quick_access,id.pin_current_folder_to_quick_access,id.pin_to_start_menu)
	pos="top" menu=loc.pin_unpin)

modify(type="dir.back|drive.back" where=!taraseo_keep_native && this.id==id.customize_this_folder pos=1 sep="top" menu=loc.file_manage)

modify(mode=mode.multiple
	where=!taraseo_keep_native && !str.contains(this.name, "quick share") && !str.contains(this.name, "nearby share") && (str.empty(taraseo_never_hide) || !str.contains(this.name, taraseo_never_hide)) && this.id(
		id.send_to,
		id.share,
		id.create_shortcut,
		id.set_as_desktop_background,
		id.rotate_left,
		id.rotate_right,
		id.map_network_drive,
		id.disconnect_network_drive,
		id.format,
		id.eject,
		id.give_access_to,
		id.include_in_library,
		id.print
	)
	pos=1 menu=title.more_options)
