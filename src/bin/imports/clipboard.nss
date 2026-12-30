// SPDX-FileCopyrightText: 2026 Haggi Tlahuisca
// SPDX-License-Identifier: AGPL-3.0-only
// Additional terms apply under Section 7; see ADDITIONAL_TERMS.md.

/*
	Acciones de portapapeles y rutas.

	Unifica en un solo lugar las funciones de portapapeles: «Pegar enlace
	simbólico» en el fondo de carpeta (crea enlaces simbólicos para los elementos
	copiados en el portapapeles) y el menú «Copiar ruta» (ruta completa, destino
	de acceso directo, carpeta padre, nombre, título sin extensión y extensión),
	ocultando la opción duplicada «Copiar como ruta» nativa de Windows.
*/

// Oculta las entradas nativas «Copiar como ruta» / «Copiar ruta» para evitar duplicarlas con el menú de abajo.
modify(where=this.id(id.copy_as_path, id.copy_path) vis=vis.remove)

item(type='back' where=io.dir.exists(sel.path)
	title=loc.paste_symbolic_link image=icon.paste_shortcut
	tip=loc.paste_symbolic_link_tip pos=indexof(str.replace(title.paste_shortcut, '&', ''), 1)
	admin=true window=hidden
	cmd='powershell.exe'
	args=`-NoProfile -STA -Command "Add-Type -AssemblyName System.Windows.Forms; $files = [System.Windows.Forms.Clipboard]::GetFileDropList(); foreach ($f in $files) { $name = Split-Path -Leaf $f; $dst = Join-Path '@sel.path' $name; if (-not (Test-Path -LiteralPath $dst)) { New-Item -ItemType SymbolicLink -Path $dst -Target $f | Out-Null } }"`)

menu(where=sel.count>0 type='file|dir|drive|namespace|back' mode="multiple" title=title.copy_path image=icon.copy_path)
{
	item(where=sel.count > 1 title=loc.copy_multiple_paths cmd=command.copy(sel(false, "\n")))
	item(mode="single" title=@sel.path tip=sel.path cmd=command.copy(sel.path))
	item(mode="single" type='file' separator="before" where=length(sel.lnk)>0 title=sel.lnk cmd=command.copy(sel.lnk))
	separator
	item(mode="single" where=@sel.parent.len>3 title=sel.parent cmd=@command.copy(sel.parent))
	separator
	item(mode="single" type='file|dir|back.dir' title=sel.file.name cmd=command.copy(sel.file.name))
	item(mode="single" type='file' where=sel.file.len != sel.file.title.len title=@sel.file.title cmd=command.copy(sel.file.title))
	item(mode="single" type='file' where=sel.file.ext.len>0 title=sel.file.ext cmd=command.copy(sel.file.ext))
}
