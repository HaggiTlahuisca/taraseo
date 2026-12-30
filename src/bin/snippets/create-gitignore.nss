// Nuevo .gitignore
// Fragmento adaptado para Taraseo (derivado de Nilesoft Shell Pro, licencia MIT; ver Licencias de terceros/LICENSE-Shell-pro y PROVENANCE.md).
// Actívalo o desactívalo en la página Fragmentos de la aplicación.
//
// Haz clic derecho en el espacio vacío de una carpeta > Nuevo .gitignore.
// Crea un archivo .gitignore con reglas comunes (archivos del sistema,
// editores, salida de compilación, dependencias y registros). Si ya existe uno,
// lo deja intacto y muestra un aviso.
item(type='back.dir' mode='single' title='Nuevo .gitignore' image=icon.new_file
	cmd=if(path.exists(path.combine(sel.curdir, '.gitignore')),
		msg('Esta carpeta ya contiene un archivo .gitignore.', app.name, msg.ok | msg.info),
		io.file.create(path.combine(sel.curdir, '.gitignore'),
			"# Archivos del sistema\nThumbs.db\ndesktop.ini\n.DS_Store\n\n# Editores\n.vs/\n.vscode/\n.idea/\n*.swp\n\n# Salida de compilación\nbin/\nobj/\nbuild/\ndist/\nout/\n\n# Dependencias\nnode_modules/\n.venv/\n__pycache__/\n\n# Registros y configuración local\n*.log\n.env\n")))
