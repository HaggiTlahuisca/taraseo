// Herramientas rápidas
// Fragmento adaptado para Taraseo (derivado de Nilesoft Shell Pro, licencia MIT; ver Licencias de terceros/LICENSE-Shell-pro y PROVENANCE.md).
// Actívalo o desactívalo en la página Fragmentos de la aplicación.
//
// Copia datos de este equipo, guarda una carpeta como marcador para volver a
// ella desde cualquier clic derecho y copia rutas en el formato que necesite
// otro programa. El marcador se guarda para esta cuenta de Windows (app.set)
// hasta que decidas borrarlo.

menu(title='Herramientas rápidas' image=image.mdl(\uE945))
{
	menu(title='Información del equipo (clic para copiar)' image=image.mdl(\uE946))
	{
		item(title=str.fmt('Pantalla: {0} x {1}', sys.screen.width, sys.screen.height)
			cmd=clipboard.set(str.fmt('{0} x {1}', sys.screen.width, sys.screen.height)))
		item(title=str.fmt('Pantallas: {0}', sys.screen.count) cmd=clipboard.set(sys.screen.count))
		item(title=str.fmt('Memoria: {0} MB libres de {1} MB', sys.memory.free, sys.memory.total)
			cmd=clipboard.set(str.fmt('{0} MB libres de {1} MB', sys.memory.free, sys.memory.total)))
		item(title=str.fmt('Procesadores: {0}', sys.cpu.count) cmd=clipboard.set(sys.cpu.count))
		item(title=str.fmt('Batería: {0}%{1}', sys.power.battery, if(sys.power.is_charging, ', cargando', ''))
			where=sys.power.battery >= 0 cmd=clipboard.set(str.fmt('{0}%', sys.power.battery)))
		item(title=str.fmt('Idioma: {0}', sys.lang.full) cmd=clipboard.set(sys.lang.full))
	}

	separator

	item(title='Marcar esta carpeta' image=image.mdl(\uE718)
		cmd=app.set('quick-tools-bookmark', if(sel.type == type.dir, sel.path, sel.dir)))
	item(title='Abrir marcador: ' + app.get('quick-tools-bookmark') image=image.mdl(\uE8B7)
		where=app.exists('quick-tools-bookmark') cmd=app.get('quick-tools-bookmark'))
	item(title='Borrar marcador' where=app.exists('quick-tools-bookmark')
		cmd=app.remove('quick-tools-bookmark'))

	separator

	item(title='Copiar ruta como...' image=image.mdl(\uE8C8) where=sel.count > 0
		cmd=if(input('Copiar ruta como', 'Formato', '', ['Windows', 'Barras diagonales (/)', 'Entre comillas', 'URL de archivo'], 0),
			clipboard.set(
				if(input.selected == 1, str.replace(sel.path, '\', '/'),
				if(input.selected == 2, '"' + sel.path + '"',
				if(input.selected == 3, 'file:///' + str.replace(sel.path, '\', '/'),
				sel.path))))))
}
