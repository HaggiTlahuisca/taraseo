// Comprimir cada uno en su propio .7z
// Fragmento adaptado para Taraseo (derivado de Nilesoft Shell Pro, licencia MIT; ver Licencias de terceros/LICENSE-Shell-pro y PROVENANCE.md).
// Actívalo o desactívalo en la página Fragmentos de la aplicación.
//
// Selecciona varios archivos o carpetas > Comprimir cada uno en .7z. Cada
// elemento recibe su propio archivo comprimido junto a él ("fotos" genera
// "fotos.7z"). Si ya existe un archivo con ese nombre, 7-Zip añade el contenido
// al existente. Requiere 7-Zip (64 bits, en Archivos de programa).
item(where=path.exists(sys.prog + '\7-Zip\7z.exe') type='file|dir' mode='multiple' invoke='multiple'
	title='Comprimir cada uno en su propio .7z' image='@sys.prog\7-Zip\7zFM.exe' window=minimized
	cmd='@sys.prog\7-Zip\7z.exe' args=`a -t7z -mx=7 "@(sel.path).7z" "@sel.path"`)
