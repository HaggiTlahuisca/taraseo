// Buscar en VirusTotal
// Fragmento adaptado para Taraseo (derivado de Nilesoft Shell Pro, licencia MIT; ver Licencias de terceros/LICENSE-Shell-pro y PROVENANCE.md).
// Actívalo o desactívalo en la página Fragmentos de la aplicación.
//
// Haz clic derecho en un archivo > Buscar en VirusTotal. Calcula localmente el
// hash SHA-256 del archivo y abre el informe correspondiente en el navegador.
// Solo se envía el hash, nunca el archivo en sí. Si VirusTotal no lo ha
// analizado antes, la página lo indicará.
item(type='file' mode='single' title='Buscar en VirusTotal' image=image.mdl(\uE721) window=hidden cmd='powershell.exe'
	args=`-NoProfile -NonInteractive -Command "Start-Process ('https://www.virustotal.com/gui/file/' + (Get-FileHash -LiteralPath '@str.replace(sel.path, "'", "''")' -Algorithm SHA256).Hash)"`)
