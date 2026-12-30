// Ejecutar con argumentos
// Fragmento adaptado para Taraseo (derivado de Nilesoft Shell Pro, licencia MIT; ver Licencias de terceros/LICENSE-Shell-pro y PROVENANCE.md).
// Actívalo o desactívalo en la página Fragmentos de la aplicación.
//
// Haz clic derecho en un programa (.exe) o archivo por lotes (.bat, .cmd) >
// Ejecutar con argumentos. Se abre un cuadro para escribir los argumentos y
// luego se inicia el programa en su carpeta. Cancela para no ejecutar nada.
item(type='file' find='."exe"|."bat"|."cmd"|."com"' mode='single' title='Ejecutar con argumentos' image=image.mdl(\uE768)
	cmd=if(input('Ejecutar con argumentos', 'Argumentos para ' + sel.name), shell(sel.path, input.result)))
