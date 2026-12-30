// Comprimir en ZIP
// Fragmento adaptado para Taraseo (derivado de Nilesoft Shell Pro, licencia MIT; ver Licencias de terceros/LICENSE-Shell-pro y PROVENANCE.md).
// Actívalo o desactívalo en la página Fragmentos de la aplicación.
//
// Haz clic derecho en archivos o carpetas > Comprimir en ZIP. El archivo ZIP
// se crea junto a ellos: un elemento genera "<nombre>.zip" y varios generan
// "<nombre de la carpeta>.zip". Nunca sobrescribe un ZIP existente: agrega
// " (2)", " (3)", etc. Usa Compress-Archive de PowerShell, incluido en Windows.
item(type='file|dir' mode='multiple' title='Comprimir en ZIP' image=icon.compressed window=hidden cmd='powershell.exe'
	args=`-NoProfile -NonInteractive -Command "$items = '@str.replace(sel(false, "|"), "'", "''")' -split '\|'; $base = '@str.replace(path.combine(sel.parent, if(sel.count == 1, sel.title, sel.parent.name)), "'", "''")'; $dest = $base + '.zip'; $n = 2; while (Test-Path -LiteralPath $dest) { $dest = $base + ' (' + $n + ').zip'; $n++ }; Compress-Archive -LiteralPath $items -DestinationPath $dest"`)
