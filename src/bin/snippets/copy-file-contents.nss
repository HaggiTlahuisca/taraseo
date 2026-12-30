// Copiar contenido del archivo
// Fragmento adaptado para Taraseo (derivado de Nilesoft Shell Pro, licencia MIT; ver Licencias de terceros/LICENSE-Shell-pro y PROVENANCE.md).
// Actívalo o desactívalo en la página Fragmentos de la aplicación.
//
// Haz clic derecho en un archivo de texto (.txt, .md, .log, .json, código...) >
// Copiar contenido. El texto del archivo se copia al portapapeles sin abrirlo.
// Se omiten archivos mayores de 1 MB para evitar saturar el portapapeles.
item(type='file' mode='single' title='Copiar contenido' image=icon.copy
	find='."txt"|."md"|."log"|."csv"|."json"|."xml"|."yml"|."yaml"|."ini"|."toml"|."nss"|."html"|."css"|."js"|."ts"|."py"|."ps1"|."bat"|."cmd"|."c"|."cpp"|."h"|."cs"|."java"|."rs"|."go"|."sql"'
	where=io.file.size(sel.path) < 1048576
	cmd=command.copy(io.file.read(sel.path)))
