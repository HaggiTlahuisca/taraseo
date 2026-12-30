// Copiar árbol de carpetas
// Fragmento adaptado para Taraseo (derivado de Nilesoft Shell Pro, licencia MIT; ver Licencias de terceros/LICENSE-Shell-pro y PROVENANCE.md).
// Actívalo o desactívalo en la página Fragmentos de la aplicación.
//
// Haz clic derecho en una carpeta (o en su espacio vacío) > Copiar árbol de
// carpetas. Copia al portapapeles las subcarpetas y archivos en formato de
// árbol mediante el comando "tree /f /a" de Windows, útil para notas y reportes.
item(type='dir|back.dir' mode='single' title='Copiar árbol de carpetas' image=image.mdl(\uE8B7) window=hidden cmd='powershell.exe'
	args=`-NoProfile -NonInteractive -Command "tree.com '@str.replace(if(sel.back, sel.curdir, sel.path), "'", "''")' /f /a | Set-Clipboard"`)
