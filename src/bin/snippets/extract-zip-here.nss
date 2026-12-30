// Extraer ZIP en una carpeta
// Fragmento adaptado para Taraseo (derivado de Nilesoft Shell Pro, licencia MIT; ver Licencias de terceros/LICENSE-Shell-pro y PROVENANCE.md).
// Actívalo o desactívalo en la página Fragmentos de la aplicación.
//
// Haz clic derecho en un archivo .zip > Extraer en carpeta. Extrae todo su
// contenido en una carpeta nueva junto al ZIP con su mismo nombre en un solo
// clic. Nunca mezcla archivos en una carpeta existente: añade " (2)", " (3)",
// etc. Utiliza Expand-Archive de PowerShell.
item(type='file' find='."zip"' mode='multiple' invoke='multiple' title='Extraer en carpeta' image=icon.extract_all window=hidden cmd='powershell.exe'
	args=`-NoProfile -NonInteractive -Command "$base = '@str.replace(path.combine(sel.parent, sel.title), "'", "''")'; $dest = $base; $n = 2; while (Test-Path -LiteralPath $dest) { $dest = $base + ' (' + $n + ')'; $n++ }; Expand-Archive -LiteralPath '@str.replace(sel.path, "'", "''")' -DestinationPath $dest"`)
