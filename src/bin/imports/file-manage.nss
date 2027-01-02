/*
	Menú «Gestión de archivos».

	Reúne herramientas frecuentes sobre archivos y carpetas: cambiar extensión,
	selección rápida, tomar posesión con permisos de administrador, editar
	atributos (oculto, sistema, solo lectura, archivo), registrar o anular
	bibliotecas DLL/OCX y abrir opciones de carpeta.
*/

menu(where=sel.count>0 type='file|dir|drive|namespace|back' mode="multiple" title=loc.file_manage image=\uE253)
{
	item(mode="single" type="file" title=loc.change_extension image=\uE0B5 cmd=if(input(loc.change_extension, loc.type_extension),
		io.rename(sel.path, path.join(sel.dir, sel.file.title + "." + input.result))))

	menu(separator="after" image=\uE290 title=title.select)
	{
		item(title=loc.all image=icon.select_all cmd=command.select_all)
		item(title=loc.invert image=icon.invert_selection cmd=command.invert_selection)
		item(title=loc.none image=icon.select_none cmd=command.select_none)
	}

	// Se ejecuta con elevación: otorga control total al grupo Administradores y al
	// usuario actual, y luego transfiere la propiedad al usuario que inició sesión.
	item(type='file|dir|back.dir|drive' title=loc.take_ownership image=[\uE194,#f00] admin
		cmd args='/K takeown /f "@sel.path" @if(sel.type==1,null,"/r /d y") && icacls "@sel.path" /grant *S-1-5-32-544:F "@user.name":F @if(sel.type==1,"/c /l","/t /c /l /q") && icacls "@sel.path" /setowner "@user.name" @if(sel.type==1,"/c /l","/t /c /l /q")')
	separator

	menu(type='file|dir|back.dir' mode="single" where=sel.type!=type.remote title=loc.attributes image=icon.properties)
	{
		$atrr = io.attributes(sel.path)
		item(title=loc.hidden checked=io.attribute.hidden(atrr)
			cmd args='/c ATTRIB @if(io.attribute.hidden(atrr),"-","+")H "@sel.path"' window=hidden)

		item(title=loc.system checked=io.attribute.system(atrr)
			cmd args='/c ATTRIB @if(io.attribute.system(atrr),"-","+")S "@sel.path"' window=hidden)

		item(title=loc.readonly checked=io.attribute.readonly(atrr)
			cmd args='/c ATTRIB @if(io.attribute.readonly(atrr),"-","+")R "@sel.path"' window=hidden)

		item(title=loc.archive checked=io.attribute.archive(atrr)
			cmd args='/c ATTRIB @if(io.attribute.archive(atrr),"-","+")A "@sel.path"' window=hidden)
		separator
		item(title=loc.created keys=io.dt.created(sel.path, 'y/m/d') cmd=io.dt.created(sel.path,2000,1,1) vis=label)
		item(title=loc.modified keys=io.dt.modified(sel.path, 'y/m/d') cmd=io.dt.modified(sel.path,2000,1,1) vis=label)
		item(title=loc.accessed keys=io.dt.accessed(sel.path, 'y/m/d') cmd=io.dt.accessed(sel.path,2000,1,1) vis=label)
	}

	menu(mode="single" type='file' find='."dll"|."ocx"' separator="before" title=loc.register_server image=\uea86)
	{
		item(title=loc.register admin cmd='regsvr32.exe' args='@sel.path.quote' invoke="multiple")
		item(title=loc.unregister admin cmd='regsvr32.exe' args='/u @sel.path.quote' invoke="multiple")
	}

	item(where=!wnd.is_desktop title=title.folder_options image=icon.folder_options cmd=command.folder_options)
}
