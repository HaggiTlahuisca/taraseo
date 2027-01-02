settings
{
	priority=1

	// Los submenús se abren 200 ms después de pasar el puntero mientras el menú
	// de Taraseo está abierto (SPI_SETMENUSHOWDELAY). Borra esta línea o
	// desactívala en TaraseoApp (Comportamiento) para usar el valor de Windows.
	showdelay = 200

	// Opciones para permitir la modificación de elementos del sistema
	modify.remove.duplicate=1
	tip.enabled=true

	// Habilitar los menús de Taraseo también en administradores de archivos de terceros
	// (Total Commander, XYplorer, Double Commander, Everything, etc.).
	filemanagers=true
}

// Localización
// Español (es-MX.nss) se carga siempre primero como idioma base para que
// cualquier clave sin traducir recurra a él; después se aplica la coincidencia
// más cercana a sys.lang:
//   localidad exacta (de-DE.nss) -> idioma base (de.nss) -> es-MX.nss
// path.exists() resuelve rutas relativas respecto al proceso anfitrión, por lo
// que se construye la ruta absoluta con app.dir.
$loc_path=app.dir + '\imports\lang\'
$loc_lang=if(str.contains(sys.lang, '-'), str.left(sys.lang, str.find(sys.lang, '-')), sys.lang)
// Noruego: Windows informa nb-NO o nn-NO; el archivo es no.nss
// Chino: Hong Kong, Macao y zh-Hant-* usan tradicional (zh-TW.nss); el resto simplificado (zh-CN.nss)
$loc_zh=if(str.contains(sys.lang, 'Hant') || (!str.contains(sys.lang, 'Hans') && (str.contains(sys.lang, '-HK') || str.contains(sys.lang, '-MO'))), 'zh-TW', 'zh-CN')
$loc_base=if(loc_lang == 'es', 'es-MX', if(loc_lang == 'nb' || loc_lang == 'nn', 'no', if(loc_lang == 'zh', loc_zh, loc_lang)))
import lang loc_path + "es-MX.nss"
import lang if(path.exists(loc_path + sys.lang + ".nss"),
               loc_path + sys.lang + ".nss",
               if(path.exists(loc_path + loc_base + ".nss"),
                  loc_path + loc_base + ".nss",
                  loc_path + "es-MX.nss"))

// or import lang 'imports/lang/es-MX.nss'

// Perfil de personalización de menús nativos (usado por imports/modify.nss):
//   0 = «Taraseo unificado» (predeterminado): oculta y agrupa entradas nativas redundantes.
//   1 = «Conservar entradas de Windows y terceros»: conserva intactas las entradas nativas.
$taraseo_keep_native = 0
// Texto de un elemento adicional que nunca debe ocultarse ni moverse (opcional).
$taraseo_never_hide = ""

import 'imports/theme.nss'
import 'imports/images.nss'
import 'imports/modify.nss'

menu(mode="multiple" title=loc.pin_unpin image=icon.pin)
{
}

menu(mode="multiple" title=title.more_options image=icon.more_options)
{
}

import 'imports/clipboard.nss'
import 'imports/new.nss'
import 'imports/file-manage.nss'
import 'imports/develop.nss'
import 'imports/goto.nss'
import 'imports/taskbar.nss'
import 'imports/tha.nss'
