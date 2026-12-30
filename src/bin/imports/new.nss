// SPDX-FileCopyrightText: 2026 Haggi Tlahuisca
// SPDX-License-Identifier: AGPL-3.0-only
// Additional terms apply under Section 7; see ADDITIONAL_TERMS.md.

/*
	Menú «Nuevo» unificado de Taraseo (carpetas y archivos).

	Desactiva por defecto el submenú nativo «Nuevo» de Windows y lo sustituye por
	un menú unificado para crear carpetas y archivos vacíos (.txt, .md, .py, .xml,
	.json, .html, .rtf, .docx, .pptx, .xlsx, .odt, .ods y .odp). Cada carpeta o
	archivo creado se selecciona de inmediato en el Explorador de archivos en modo
	de cambio de nombre —tal como lo hace Windows de forma nativa— para escribir
	un nombre propio sin sobrescribir elementos existentes.

	Si prefieres conservar también el submenú nativo «Nuevo» de Windows, comenta
	la línea `modify(...)` de abajo.
*/

// Desactiva por defecto la opción nativa «Nuevo» de Windows.
modify(type='back|desktop' where=this.id==id.new vis=vis.remove)

menu(type='back|desktop' mode="single" where=io.dir.exists(sel.path) pos="top" title=title.new image=icon.new sep="bottom")
{
	$dt = sys.datetime("ymdHMSs")

	// Carpetas nuevas (al crearse quedan seleccionadas para escribir nombre propio)
	$dir_default = path.combine(sel.path, loc.new_folder)
	item(title=loc.new_folder image=icon.new_folder
		cmd=io.dir.create(if(path.exists(dir_default), path.combine(sel.path, loc.new_folder + ' ' + dt), dir_default)))
	item(title=loc.new_folder + ' (' + loc.datetime + ')' image=icon.new_folder
		cmd=io.dir.create(path.combine(sel.path, dt)))
	item(title=loc.new_folder + ' (' + loc.guid + ')' image=icon.new_folder
		cmd=io.dir.create(path.combine(sel.path, str.guid)))

	separator

	// Archivos de texto y código (vacíos, con cambio de nombre inmediato)
	$f_txt = path.combine(sel.path, loc.new_file + '.txt')
	item(title=loc.tools_new_txt image=icon.new_file
		cmd=io.file.create(if(path.exists(f_txt), path.combine(sel.path, loc.new_file + ' ' + dt + '.txt'), f_txt), '', true))

	$f_md = path.combine(sel.path, loc.new_file + '.md')
	item(title=loc.tools_new_md image=icon.new_file
		cmd=io.file.create(if(path.exists(f_md), path.combine(sel.path, loc.new_file + ' ' + dt + '.md'), f_md), '', true))

	$f_py = path.combine(sel.path, loc.new_file + '.py')
	item(title=loc.tools_new_py image=icon.new_file
		cmd=io.file.create(if(path.exists(f_py), path.combine(sel.path, loc.new_file + ' ' + dt + '.py'), f_py), '', true))

	$f_xml = path.combine(sel.path, loc.new_file + '.xml')
	item(title='XML (.xml)' image=icon.new_file
		cmd=io.file.create(if(path.exists(f_xml), path.combine(sel.path, loc.new_file + ' ' + dt + '.xml'), f_xml), '', true))

	$f_json = path.combine(sel.path, loc.new_file + '.json')
	item(title='JSON (.json)' image=icon.new_file
		cmd=io.file.create(if(path.exists(f_json), path.combine(sel.path, loc.new_file + ' ' + dt + '.json'), f_json), '', true))

	$f_html = path.combine(sel.path, loc.new_file + '.html')
	item(title='HTML (.html)' image=icon.new_file
		cmd=io.file.create(if(path.exists(f_html), path.combine(sel.path, loc.new_file + ' ' + dt + '.html'), f_html), '', true))

	$f_rtf = path.combine(sel.path, loc.new_file + '.rtf')
	item(title='Texto enriquecido (.rtf)' image=icon.new_file
		cmd=io.file.create(if(path.exists(f_rtf), path.combine(sel.path, loc.new_file + ' ' + dt + '.rtf'), f_rtf), '', true))

	separator

	// Documentos de ofimática (vacíos, con cambio de nombre inmediato)
	$f_docx = path.combine(sel.path, loc.new_file + '.docx')
	item(title='Documento de Word (.docx)' image=icon.new_file
		cmd=io.file.create(if(path.exists(f_docx), path.combine(sel.path, loc.new_file + ' ' + dt + '.docx'), f_docx), '', true))

	$f_pptx = path.combine(sel.path, loc.new_file + '.pptx')
	item(title='Presentación de PowerPoint (.pptx)' image=icon.new_file
		cmd=io.file.create(if(path.exists(f_pptx), path.combine(sel.path, loc.new_file + ' ' + dt + '.pptx'), f_pptx), '', true))

	$f_xlsx = path.combine(sel.path, loc.new_file + '.xlsx')
	item(title='Hoja de cálculo de Excel (.xlsx)' image=icon.new_file
		cmd=io.file.create(if(path.exists(f_xlsx), path.combine(sel.path, loc.new_file + ' ' + dt + '.xlsx'), f_xlsx), '', true))

	separator

	// Documentos OpenDocument / LibreOffice (vacíos, con cambio de nombre inmediato)
	$f_odt = path.combine(sel.path, loc.new_file + '.odt')
	item(title='Documento OpenDocument (.odt)' image=icon.new_file
		cmd=io.file.create(if(path.exists(f_odt), path.combine(sel.path, loc.new_file + ' ' + dt + '.odt'), f_odt), '', true))

	$f_ods = path.combine(sel.path, loc.new_file + '.ods')
	item(title='Hoja de cálculo OpenDocument (.ods)' image=icon.new_file
		cmd=io.file.create(if(path.exists(f_ods), path.combine(sel.path, loc.new_file + ' ' + dt + '.ods'), f_ods), '', true))

	$f_odp = path.combine(sel.path, loc.new_file + '.odp')
	item(title='Presentación OpenDocument (.odp)' image=icon.new_file
		cmd=io.file.create(if(path.exists(f_odp), path.combine(sel.path, loc.new_file + ' ' + dt + '.odp'), f_odp), '', true))
}
