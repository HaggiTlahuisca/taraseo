// Desbloquear archivos descargados
// Fragmento adaptado para Taraseo (derivado de Nilesoft Shell Pro, licencia MIT; ver Licencias de terceros/LICENSE-Shell-pro y PROVENANCE.md).
// Actívalo o desactívalo en la página Fragmentos de la aplicación.
//
// Windows marca los archivos descargados de internet para abrirlos en vista
// protegida o pedir confirmación antes de ejecutarlos. «Desbloquear» quita esa
// marca de los archivos seleccionados (Unblock-File de PowerShell), igual que
// la casilla Desbloquear en Propiedades. En una carpeta desbloquea todo su
// contenido. Úsalo solo con archivos de confianza.
item(type='file' mode='multiple' invoke='multiple' title='Desbloquear' image=image.mdl(\uE785) window=hidden cmd='powershell.exe'
	args=`-NoProfile -NonInteractive -Command "Unblock-File -LiteralPath '@str.replace(sel.path, "'", "''")'"`)
item(type='dir' mode='multiple' invoke='multiple' title='Desbloquear archivos del interior' image=image.mdl(\uE785) window=hidden cmd='powershell.exe'
	args=`-NoProfile -NonInteractive -Command "Get-ChildItem -LiteralPath '@str.replace(sel.path, "'", "''")' -Recurse -File | Unblock-File"`)
