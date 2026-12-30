// Copiar hash del archivo
// Fragmento adaptado para Taraseo (derivado de Nilesoft Shell Pro, licencia MIT; ver Licencias de terceros/LICENSE-Shell-pro y PROVENANCE.md).
// Actívalo o desactívalo en la página Fragmentos de la aplicación.
//
// Haz clic derecho en un archivo > Copiar hash > SHA-256, SHA-1 o MD5.
// Get-FileHash de PowerShell calcula el resumen en minúsculas y lo copia al
// portapapeles. Todo se ejecuta localmente en tu equipo.
menu(type='file' mode='single' title='Copiar hash' image=icon.copy)
{
	item(title='SHA-256' window=hidden cmd='powershell.exe'
		args=`-NoProfile -NonInteractive -Command "(Get-FileHash -LiteralPath '@str.replace(sel.path, "'", "''")' -Algorithm SHA256).Hash.ToLower() | Set-Clipboard"`)
	item(title='SHA-1' window=hidden cmd='powershell.exe'
		args=`-NoProfile -NonInteractive -Command "(Get-FileHash -LiteralPath '@str.replace(sel.path, "'", "''")' -Algorithm SHA1).Hash.ToLower() | Set-Clipboard"`)
	item(title='MD5' window=hidden cmd='powershell.exe'
		args=`-NoProfile -NonInteractive -Command "(Get-FileHash -LiteralPath '@str.replace(sel.path, "'", "''")' -Algorithm MD5).Hash.ToLower() | Set-Clipboard"`)
}
