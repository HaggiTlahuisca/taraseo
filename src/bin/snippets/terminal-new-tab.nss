// Abrir en una pestaña nueva de Windows Terminal
// Fragmento adaptado para Taraseo (derivado de Nilesoft Shell Pro, licencia MIT; ver Licencias de terceros/LICENSE-Shell-pro y PROVENANCE.md).
// Actívalo o desactívalo en la página Fragmentos de la aplicación.
//
// Haz clic derecho en una carpeta, unidad o espacio vacío de una carpeta >
// Abrir en una pestaña nueva de Terminal. Abre la carpeta como una pestaña
// nueva en la última ventana usada de Windows Terminal. Requiere Windows Terminal.
item(where=package.exists("WindowsTerminal") type='dir|back.dir|drive|back.drive' mode='single'
	title='Abrir en una pestaña nueva de Terminal' image=icon.open_new_tab cmd='wt.exe'
	args=`-w 0 nt -d "@sel.path\."`)
