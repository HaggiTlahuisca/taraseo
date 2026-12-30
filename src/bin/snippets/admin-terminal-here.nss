// Abrir aquí como administrador
// Fragmento adaptado para Taraseo (derivado de Nilesoft Shell Pro, licencia MIT; ver Licencias de terceros/LICENSE-Shell-pro y PROVENANCE.md).
// Actívalo o desactívalo en la página Fragmentos de la aplicación.
//
// Haz clic derecho en una carpeta, unidad o espacio vacío de una carpeta >
// Abrir aquí como administrador > Símbolo del sistema o PowerShell. Windows
// pedirá permiso (UAC) primero; la ventana se abrirá en esa carpeta. Los
// comandos ejecutados ahí pueden modificar el equipo, así que ciérrala al terminar.
menu(type='dir|back.dir|drive|back.drive' mode='single' title='Abrir aquí como administrador' image=icon.run_as_administrator)
{
	item(title='Símbolo del sistema' admin image=icon.command_prompt cmd='cmd.exe'
		args=`/k pushd "@sel.dir"`)
	item(title='PowerShell' admin image=icon.windows_powershell cmd='powershell.exe'
		args=`-NoExit -NoProfile -Command "Set-Location -LiteralPath '@str.replace(sel.dir, "'", "''")'"`)
}
