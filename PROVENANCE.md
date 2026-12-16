# Registro de procedencia de código (Provenance)

Este archivo documenta el origen de cada archivo o componente del proyecto
que no fue escrito desde cero por el equipo del proyecto. Debe actualizarse
cada vez que se cree, copie, adapte o elimine un archivo proveniente de
terceros.

## Licencia general del proyecto

- **Licencia del proyecto combinado:** AGPL-3.0-only
- **Texto completo:** ver `LICENSE` en la raíz del proyecto.

## Licencias de terceros (gestión manual por el equipo)

Los textos completos de las licencias de terceros son gestionados
manualmente por el equipo del proyecto y se encuentran en la carpeta
`Licencias de terceros/` en la raíz del proyecto.

**Instrucción para el agente:** NO crear carpetas `LICENSES/` ni duplicar
archivos de licencia. NO modificar ni borrar los archivos de la carpeta
`Licencias de terceros/`. Si en el futuro se incorpora un componente de
otro origen, solo anotarlo en este documento para que el equipo agregue
su archivo de licencia correspondiente.

### Archivos de licencia existentes

| Componente | Licencia | Titular de derechos | Ruta del archivo de licencia |
|---|---|---|---|
| Nilesoft Shell (original) | MIT | Nilesoft | `Licencias de terceros/LICENSE-Shell` |
| Nilesoft Shell Pro (fork) | MIT | Nilesoft | `Licencias de terceros/LICENSE-Shell-pro` |
| Microsoft Detours | MIT | Microsoft Corporation | `Licencias de terceros/LICENSE-Detours` |
| doctest | MIT | Viktor Kirilov | `Licencias de terceros/LICENSE-doctest` |
| nlohmann/json | MIT | Niels Lohmann | `Licencias de terceros/LICENSE-nlohmann` |
| RubicBG (snippets) | CC0 1.0 Universal | Titular original de RubicBG (ver texto de la licencia) | `Licencias de terceros/LICENSE-rubicbg` |
| ThorVG (v1.1.4) | MIT | ThorVG project | `Licencias de terceros/LICENSE-ThorVG` |
| Slint (v1.18.1) | GNU GPL-3.0 | SixtyFPS GmbH | `Licencias de terceros/LICENSE-Slint` |

> Nota: ambos archivos contienen la licencia MIT completa con el aviso
> `Copyright (c) Nilesoft`. Se conservan por separado para mantener la
> trazabilidad de cada repositorio de origen.

## Repositorios de origen

### 1. Nilesoft Shell (original)

- **URL:** https://github.com/moudey/Shell
- **Licencia:** MIT (`Copyright (c) Nilesoft`)
- **Archivo de licencia original:** `LICENSE` (raíz del repo)
- **Copia local de licencia en este proyecto:** `Licencias de terceros/LICENSE-Shell`
- **Commit/versión de referencia:** pendiente de confirmar por el equipo (copia local sin acceso a red; carpeta `Shell` de consulta)

### 2. Nilesoft Shell Pro (fork)

- **URL:** https://github.com/NilesoftShellPro/Shell
- **Licencia:** MIT (`Copyright (c) Nilesoft`)
- **Archivo de licencia original:** `LICENSE-pro.txt` (raíz del repo)
- **Copia local de licencia en este proyecto:** `Licencias de terceros/LICENSE-Shell-pro`
- **Commit/versión de referencia:** pendiente de confirmar por el equipo (copia local; carpeta `shell-pro` de consulta; última nota de cambios 2.3.3)

### 3. ThorVG

- **URL:** https://github.com/thorvg/thorvg
- **Licencia:** MIT (`Copyright (c) 2020 - 2026 ThorVG project`)
- **Archivo de licencia original:** `LICENSE` (raíz del repo)
- **Copia local de licencia en este proyecto:** `Licencias de terceros/LICENSE-ThorVG`
- **Commit/versión de referencia:** v1.1.4 (integrado en `src\3rdparty\thorvg\`, compilado como librería estática CPU+SVG mediante `src\3rdparty\thorvg\vc\thorvg.vcxproj`)

### 4. Slint

- **URL:** https://github.com/slint-ui/slint
- **Licencia:** GNU GPL-3.0 (compatible con AGPL-3.0-only mediante la Sección 13 de ambas licencias)
- **Archivo de licencia original:** `LICENSES/GPL-3.0-only.txt`
- **Copia local de licencia en este proyecto:** `Licencias de terceros/LICENSE-Slint`
- **Commit/versión de referencia:** v1.18.1 (enlazado estáticamente desde código fuente en `src\settings\cmake\SlintFromSource.cmake`)

## Registro de archivos incorporados

### Íconos e icon font derivados de images.nss (fase de íconos, 15 de diciembre de 2026)

| Archivo en este proyecto | Archivo/ruta en el repo fork | Tipo | Estado | Notas |
|---|---|---|---|---|
| `src\shared\Resource\Taraseo.ttf` | `src\bin\imports\images.nss` (definiciones SVG de íconos) | Original | Restaurado | Fuente original (174 844 bytes), restaurada el 15 de diciembre de 2026 desde `Taraseo_original.ttf`. Los íconos SVG funcionan con ThorVG. |
| `src\shared\Resource\Taraseo.ttf` (versión previa de 278 glifos, respaldo) | `src\bin\imports\images.nss` | Derivado | Respaldo | Respaldo en `files\scratch\lote_capas\respaldo\Taraseo_prueba_278.ttf`. Licencia: MIT (adaptado de Nilesoft Shell Pro). |

> Nota: los íconos derivados se consideran adaptados de Nilesoft Shell Pro bajo MIT (`Licencias de terceros/LICENSE-Shell-pro`). No se crea archivo de licencia nuevo.

### Archivos tomados de Nilesoft Shell (original)

| Archivo en este proyecto | Archivo/ruta en el repo original | Tipo | Estado | Notas |
|---|---|---|---|---|
| (ninguno por ahora) | | | | El parche de compatibilidad #700 (Windows 11 Canary/Dev) ya está incluido y mejorado en shell-pro; se conserva la versión de shell-pro. |

### Archivos tomados de Nilesoft Shell Pro (fork)

| Archivo en este proyecto | Archivo/ruta en el repo fork | Tipo | Estado | Notas |
|---|---|---|---|---|
| `src\3rdparty\detours\Makefile` | `src\3rdparty\detours\Makefile` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\3rdparty\detours\system.mak` | `src\3rdparty\detours\system.mak` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\3rdparty\detours\src\detours.cpp` | `src\3rdparty\detours\src\detours.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\3rdparty\detours\src\detours.h` | `src\3rdparty\detours\src\detours.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\3rdparty\detours\src\disasm.cpp` | `src\3rdparty\detours\src\disasm.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\3rdparty\detours\src\Makefile` | `src\3rdparty\detours\src\Makefile` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\3rdparty\detours\vc\Detours.sln` | `src\3rdparty\detours\vc\Detours.sln` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\3rdparty\detours\vc\Detours.vcxproj` | `src\3rdparty\detours\vc\Detours.vcxproj` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\3rdparty\detours\vc\Detours.vcxproj.filters` | `src\3rdparty\detours\vc\Detours.vcxproj.filters` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\3rdparty\plutosvg\plutosvg.sln` | `src\3rdparty\plutosvg\plutosvg.sln` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\plutosvg.vcxproj` | `src\3rdparty\plutosvg\plutosvg\plutosvg.vcxproj` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\plutosvg.vcxproj.filters` | `src\3rdparty\plutosvg\plutosvg\plutosvg.vcxproj.filters` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\plutosvg.vcxproj.user` | `src\3rdparty\plutosvg\plutosvg\plutosvg.vcxproj.user` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\VC-LTL.props` | `src\3rdparty\plutosvg\plutosvg\VC-LTL.props` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\plutosvg.c` | `src\3rdparty\plutosvg\plutosvg\source\plutosvg.c` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\plutosvg.h` | `src\3rdparty\plutosvg\plutosvg\source\plutosvg.h` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\plutovg-blend.c` | `src\3rdparty\plutosvg\plutosvg\source\plutovg-blend.c` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\plutovg-dash.c` | `src\3rdparty\plutosvg\plutosvg\source\plutovg-dash.c` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\plutovg-font.c` | `src\3rdparty\plutosvg\plutosvg\source\plutovg-font.c` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\plutovg-geometry.c` | `src\3rdparty\plutosvg\plutosvg\source\plutovg-geometry.c` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\plutovg-paint.c` | `src\3rdparty\plutosvg\plutosvg\source\plutovg-paint.c` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\plutovg-private.h` | `src\3rdparty\plutosvg\plutosvg\source\plutovg-private.h` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\plutovg-rle.c` | `src\3rdparty\plutosvg\plutosvg\source\plutovg-rle.c` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\plutovg.c` | `src\3rdparty\plutosvg\plutosvg\source\plutovg.c` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\plutovg.h` | `src\3rdparty\plutosvg\plutosvg\source\plutovg.h` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\stb_truetype.h` | `src\3rdparty\plutosvg\plutosvg\source\stb_truetype.h` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\sw_ft_math.c` | `src\3rdparty\plutosvg\plutosvg\source\sw_ft_math.c` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\sw_ft_math.h` | `src\3rdparty\plutosvg\plutosvg\source\sw_ft_math.h` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\sw_ft_raster.c` | `src\3rdparty\plutosvg\plutosvg\source\sw_ft_raster.c` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\sw_ft_raster.h` | `src\3rdparty\plutosvg\plutosvg\source\sw_ft_raster.h` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\sw_ft_stroker.c` | `src\3rdparty\plutosvg\plutosvg\source\sw_ft_stroker.c` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\sw_ft_stroker.h` | `src\3rdparty\plutosvg\plutosvg\source\sw_ft_stroker.h` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\plutosvg\plutosvg\source\sw_ft_types.h` | `src\3rdparty\plutosvg\plutosvg\source\sw_ft_types.h` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\bin\license.txt` | `src\bin\license.txt` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\readme.txt` | `src\bin\readme.txt` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\taraseo.nss` | `src\bin\shell.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\develop.nss` | `src\bin\imports\develop.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\file-manage.nss` | `src\bin\imports\file-manage.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\goto.nss` | `src\bin\imports\goto.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\images.nss` | `src\bin\imports\images.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\modify.nss` | `src\bin\imports\modify.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\my-tools.nss` | `src\bin\imports\my-tools.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\taskbar.nss` | `src\bin\imports\taskbar.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\terminal.nss` | `src\bin\imports\terminal.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\theme.nss` | `src\bin\imports\theme.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\ar.nss` | `src\bin\imports\lang\ar.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\de-DE.nss` | `src\bin\imports\lang\de-DE.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\en.nss` | `src\bin\imports\lang\en.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\es-ES.nss` | `src\bin\imports\lang\es-ES.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\it.nss` | `src\bin\imports\lang\it.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\ja.nss` | `src\bin\imports\lang\ja.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\ko.nss` | `src\bin\imports\lang\ko.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\nl.nss` | `src\bin\imports\lang\nl.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\no.nss` | `src\bin\imports\lang\no.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\pt-BR.nss` | `src\bin\imports\lang\pt-BR.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\ro.nss` | `src\bin\imports\lang\ro.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\ru.nss` | `src\bin\imports\lang\ru.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\sl.nss` | `src\bin\imports\lang\sl.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\tr.nss` | `src\bin\imports\lang\tr.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\uk.nss` | `src\bin\imports\lang\uk.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\zh-CN.nss` | `src\bin\imports\lang\zh-CN.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\imports\lang\zh-TW.nss` | `src\bin\imports\lang\zh-TW.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\admin-terminal-here.nss` | `src\bin\snippets\admin-terminal-here.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\catalog.json` | `src\bin\snippets\catalog.json` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\compress-zip.nss` | `src\bin\snippets\compress-zip.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\copy-file-contents.nss` | `src\bin\snippets\copy-file-contents.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\copy-file-hash.nss` | `src\bin\snippets\copy-file-hash.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\copy-folder-tree.nss` | `src\bin\snippets\copy-folder-tree.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\create-gitignore.nss` | `src\bin\snippets\create-gitignore.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\extract-zip-here.nss` | `src\bin\snippets\extract-zip-here.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\quick-tools.nss` | `src\bin\snippets\quick-tools.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\run-with-arguments.nss` | `src\bin\snippets\run-with-arguments.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\sevenzip-each.nss` | `src\bin\snippets\sevenzip-each.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\terminal-new-tab.nss` | `src\bin\snippets\terminal-new-tab.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\unblock-files.nss` | `src\bin\snippets\unblock-files.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\virustotal-lookup.nss` | `src\bin\snippets\virustotal-lookup.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\catalog.json` | `src\bin\snippets\rubicbg\catalog.json` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\LICENSE.txt` | `src\bin\snippets\rubicbg\LICENSE.txt` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-auto-shorten-long-names.nss` | `src\bin\snippets\rubicbg\rubicbg-auto-shorten-long-names.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-copy-name-list.nss` | `src\bin\snippets\rubicbg\rubicbg-copy-name-list.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-copy-path-variants.nss` | `src\bin\snippets\rubicbg\rubicbg-copy-path-variants.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-copy-shortcut-target.nss` | `src\bin\snippets\rubicbg\rubicbg-copy-shortcut-target.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-copy-url-from-shortcut.nss` | `src\bin\snippets\rubicbg\rubicbg-copy-url-from-shortcut.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-create-shortcuts.nss` | `src\bin\snippets\rubicbg\rubicbg-create-shortcuts.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-dropbox-menu.nss` | `src\bin\snippets\rubicbg\rubicbg-dropbox-menu.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-everything-search.nss` | `src\bin\snippets\rubicbg\rubicbg-everything-search.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-fast-renamer.nss` | `src\bin\snippets\rubicbg\rubicbg-fast-renamer.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-file-hash.nss` | `src\bin\snippets\rubicbg\rubicbg-file-hash.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-folder-options-menu.nss` | `src\bin\snippets\rubicbg\rubicbg-folder-options-menu.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-hide-7zip-menu.nss` | `src\bin\snippets\rubicbg\rubicbg-hide-7zip-menu.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-hide-dropbox-modern-items.nss` | `src\bin\snippets\rubicbg\rubicbg-hide-dropbox-modern-items.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-hide-nanazip-menu.nss` | `src\bin\snippets\rubicbg\rubicbg-hide-nanazip-menu.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-keyboard-shortcut-hints.nss` | `src\bin\snippets\rubicbg\rubicbg-keyboard-shortcut-hints.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-onedrive-menu.nss` | `src\bin\snippets\rubicbg\rubicbg-onedrive-menu.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-open-with-menu.nss` | `src\bin\snippets\rubicbg\rubicbg-open-with-menu.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-play-in-mpc-be.nss` | `src\bin\snippets\rubicbg\rubicbg-play-in-mpc-be.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-save-clipboard-image.nss` | `src\bin\snippets\rubicbg\rubicbg-save-clipboard-image.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-send-to-extras.nss` | `src\bin\snippets\rubicbg\rubicbg-send-to-extras.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-temporary-bookmarks.nss` | `src\bin\snippets\rubicbg\rubicbg-temporary-bookmarks.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-title-bar-window-tools.nss` | `src\bin\snippets\rubicbg\rubicbg-title-bar-window-tools.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\bin\snippets\rubicbg\rubicbg-windows-version-taskbar.nss` | `src\bin\snippets\rubicbg\rubicbg-windows-version-taskbar.nss` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\packages.config` | `src\dll\packages.config` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\Taraseo.vcxproj` | `src\dll\Taraseo.vcxproj` | Copia | Renombrado | Renombrado a `Taraseo.vcxproj`; `TargetName` cambiado de `shell` a `Taraseo` |
| `src\dll\Taraseo.vcxproj.filters` | `src\dll\Shell.vcxproj.filters` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\Taraseo.vcxproj.user` | `src\dll\Shell.vcxproj.user` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\ContextMenu.cpp` | `src\dll\src\ContextMenu.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\dija.h` | `src\dll\src\dija.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Initializer.cpp` | `src\dll\src\Initializer.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Main.cpp` | `src\dll\src\Main.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\MenuTree.cpp` | `src\dll\src\MenuTree.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\pch.h` | `src\dll\src\pch.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Selections.cpp` | `src\dll\src\Selections.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Taraseo.def` | `src\dll\src\Shell.def` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Warm.cpp` | `src\dll\src\Warm.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\ArrayExpression.cpp` | `src\dll\src\Expression\ArrayExpression.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\ArrayExpression.h` | `src\dll\src\Expression\ArrayExpression.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\Constants.h` | `src\dll\src\Expression\Constants.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\Context.cpp` | `src\dll\src\Expression\Context.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\Context.h` | `src\dll\src\Expression\Context.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\Expression.cpp` | `src\dll\src\Expression\Expression.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\Expression.h` | `src\dll\src\Expression\Expression.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\ExpressionType.h` | `src\dll\src\Expression\ExpressionType.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\FuncExpression.cpp` | `src\dll\src\Expression\FuncExpression.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\IdentExpression.h` | `src\dll\src\Expression\IdentExpression.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\LiteralExpression.h` | `src\dll\src\Expression\LiteralExpression.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\OperatorExpression.cpp` | `src\dll\src\Expression\OperatorExpression.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\OperatorExpression.h` | `src\dll\src\Expression\OperatorExpression.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\Scope.cpp` | `src\dll\src\Expression\Scope.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\Scope.h` | `src\dll\src\Expression\Scope.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\StatementExpression.h` | `src\dll\src\Expression\StatementExpression.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Expression\Variable.h` | `src\dll\src\Expression\Variable.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\AppxManifest.h` | `src\dll\src\Include\AppxManifest.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\Cache.h` | `src\dll\src\Include\Cache.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\ContextMenu.h` | `src\dll\src\Include\ContextMenu.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\Exception.h` | `src\dll\src\Include\Exception.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\FileSystemObjects.h` | `src\dll\src\Include\FileSystemObjects.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\FindPattern.h` | `src\dll\src\Include\FindPattern.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\Hooker.h` | `src\dll\src\Include\Hooker.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\IdNames.h` | `src\dll\src\Include\IdNames.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\IndexOf.h` | `src\dll\src\Include\IndexOf.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\Initializer.h` | `src\dll\src\Include\Initializer.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\Keyboard.h` | `src\dll\src\Include\Keyboard.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\Menu.h` | `src\dll\src\Include\Menu.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\MenuItem.h` | `src\dll\src\Include\MenuItem.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\MenuPlacement.h` | `src\dll\src\Include\MenuPlacement.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\NewItem.h` | `src\dll\src\Include\NewItem.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\NssFunctions.h` | `src\dll\src\Include\NssFunctions.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\OwnerDrawColors.h` | `src\dll\src\Include\OwnerDrawColors.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\RecycleBin.h` | `src\dll\src\Include\RecycleBin.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\Selections.h` | `src\dll\src\Include\Selections.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\stb_image_write.h` | `src\dll\src\Include\stb_image_write.h` | Copia adaptada | Copiado; función renombrada | Licencia real: MIT (Copyright (c) 2017 Sean Barrett), texto en la cabecera del propio archivo. Cambio: `plutovg_stbi_write_png` renombrado a `stbi_write_png_w`. |
| `src\dll\src\Include\Styles.h` | `src\dll\src\Include\Styles.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\targetver.h` | `src\dll\src\Include\targetver.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\TaskbarOrigin.h` | `src\dll\src\Include\TaskbarOrigin.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\Theme.h` | `src\dll\src\Include\Theme.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\Tip.h` | `src\dll\src\Include\Tip.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\UTheme.h` | `src\dll\src\Include\UTheme.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\Warm.h` | `src\dll\src\Include\Warm.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\win32_hook.h` | `src\dll\src\Include\win32_hook.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Include\WindowThread.h` | `src\dll\src\Include\WindowThread.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Parser\Ident.h` | `src\dll\src\Parser\Ident.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Parser\IdentHash.h` | `src\dll\src\Parser\IdentHash.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Parser\Lexer.cpp` | `src\dll\src\Parser\Lexer.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Parser\Lexer.h` | `src\dll\src\Parser\Lexer.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Parser\Parser.cpp` | `src\dll\src\Parser\Parser.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Parser\Parser.h` | `src\dll\src\Parser\Parser.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Parser\Properties.cpp` | `src\dll\src\Parser\Properties.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Parser\Token.h` | `src\dll\src\Parser\Token.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\dll\src\Parser\Verification.cpp` | `src\dll\src\Parser\Verification.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\exe\exe.vcxproj` | `src\exe\exe.vcxproj` | Copia | Modificado | `TargetName` cambiado de `shell` a `Taraseo` |
| `src\exe\exe.vcxproj.filters` | `src\exe\exe.vcxproj.filters` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\exe\exe.vcxproj.user` | `src\exe\exe.vcxproj.user` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\exe\packages.config` | `src\exe\packages.config` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\exe\src\Control.h` | `src\exe\src\Control.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\exe\src\Main.cpp` | `src\exe\src\Main.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\build.cmd` | `src\setup\build.cmd` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\ca\ca.def` | `src\setup\ca\ca.def` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\ca\ca.vcxproj` | `src\setup\ca\ca.vcxproj` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\ca\ca.vcxproj.user` | `src\setup\ca\ca.vcxproj.user` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\ca\dllmain.cpp` | `src\setup\ca\dllmain.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\ca\packages.config` | `src\setup\ca\packages.config` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\wix\setup.wixproj` | `src\setup\wix\setup.wixproj` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\wix\setup.wxs` | `src\setup\wix\setup.wxs` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\wix\ui.wxi` | `src\setup\wix\ui.wxi` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\wix\var.wxi` | `src\setup\wix\var.wxi` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\wix\res\WixUI_Banner.png` | `src\setup\wix\res\WixUI_Banner.png` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\wix\res\WixUI_Bmp_New.bmp` | `src\setup\wix\res\WixUI_Bmp_New.bmp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\wix\res\WixUI_Bmp_Up.bmp` | `src\setup\wix\res\WixUI_Bmp_Up.bmp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\wix\res\WixUI_Dialog.png` | `src\setup\wix\res\WixUI_Dialog.png` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\wix\res\WixUI_Ico_Exclam.ico` | `src\setup\wix\res\WixUI_Ico_Exclam.ico` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\setup\wix\res\WixUI_Ico_Info.ico` | `src\setup\wix\res\WixUI_Ico_Info.ico` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\ConfigCheck.h` | `src\shared\ConfigCheck.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\ConfigLocation.h` | `src\shared\ConfigLocation.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\ConfigUpgrade.h` | `src\shared\ConfigUpgrade.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\FileSystemObjects.h` | `src\shared\FileSystemObjects.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\Globals.h` | `src\shared\Globals.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\RegistryConfig.h` | `src\shared\RegistryConfig.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\Resource.h` | `src\shared\Resource.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\shared.vcxitems` | `src\shared\shared.vcxitems` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\shared.vcxitems.filters` | `src\shared\shared.vcxitems.filters` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\shared.vcxitems.user` | `src\shared\shared.vcxitems.user` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\ShippedConfigHashes.inc` | `src\shared\ShippedConfigHashes.inc` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System.h` | `src\shared\System.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\targetver.h` | `src\shared\targetver.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\VC-LTL.props` | `src\shared\VC-LTL.props` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\Library\detours-arm64.lib` | `src\shared\Library\detours-arm64.lib` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\Library\detours-x64.lib` | `src\shared\Library\detours-x64.lib` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\Library\detours-x86.lib` | `src\shared\Library\detours-x86.lib` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\Library\detours.h` | `src\shared\Library\detours.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\Library\plutosvg-arm64.lib` | `src\shared\Library\plutosvg-arm64.lib` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\shared\Library\plutosvg-x64.lib` | `src\shared\Library\plutosvg-x64.lib` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\shared\Library\plutosvg-x86.lib` | `src\shared\Library\plutosvg-x86.lib` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\shared\Library\plutosvg.h` | `src\shared\Library\plutosvg.h` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\shared\Library\plutovg.h` | `src\shared\Library\plutovg.h` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\shared\Library\PlutoVGWrap.h` | `src\shared\Library\PlutoVGWrap.h` | Copia | Eliminado | Eliminado por incompatibilidad FTL/AGPL-3.0 |
| `src\3rdparty\thorvg\*` | — (upstream ThorVG v1.1.4, MIT) | Nuevo | Integrado | Sustituto de `plutosvg` compatible con AGPL-3.0; compilación estática CPU+SVG vía `src\3rdparty\thorvg\vc\thorvg.vcxproj` |
| `src\shared\Library\ThorVGWrap.h` | — | Nuevo | Integrado | Envoltorio C++ / puente C (`__cdecl`) para rasterizado SVG a `HBITMAP` con ThorVG |
| `src\shared\Library\thorvg-x64.lib` / `thorvg-x86.lib` / `thorvg-arm64.lib` | — | Nuevo | Generado | Librerías estáticas (`/MT`, `/guard:cf`) compiladas desde `src\3rdparty\thorvg\vc\thorvg.vcxproj` |
| `src\shared\Resource\main.ico` | `src\shared\Resource\main.ico` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\Resource\manifest.txt` | `src\shared\Resource\manifest.txt` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\Resource\manifest.xml` | `src\shared\Resource\manifest.xml` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\Resource\Taraseo.rc` | `src\shared\Resource\Shell.rc` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\Resource\Taraseo.ttf` | `src\shared\Resource\Shell.ttf` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\auto_ptr.h` | `src\shared\System\auto_ptr.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\CommandLine.h` | `src\shared\System\CommandLine.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\DLL.h` | `src\shared\System\DLL.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Environment.h` | `src\shared\System\Environment.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Exception.h` | `src\shared\System\Exception.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Int.h` | `src\shared\System\Int.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Log.cpp` | `src\shared\System\Log.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Log.h` | `src\shared\System\Log.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\MemoryManager.h` | `src\shared\System\MemoryManager.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Object.h` | `src\shared\System\Object.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Collections\Array.h` | `src\shared\System\Collections\Array.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Collections\List.h` | `src\shared\System\Collections\List.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Collections\LList.h` | `src\shared\System\Collections\LList.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Collections\StringList.h` | `src\shared\System\Collections\StringList.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Diagnostics\Process.h` | `src\shared\System\Diagnostics\Process.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Diagnostics\Taraseo.h` | `src\shared\System\Diagnostics\Taraseo.h` | Copia | Renombrado | Originalmente `Shell.h`; renombrado a `Taraseo.h` por decisión del usuario (contenido sin cambios aún) |
| `src\shared\System\Diagnostics\Thread.h` | `src\shared\System\Diagnostics\Thread.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Drawing\Bitmap.h` | `src\shared\System\Drawing\Bitmap.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Drawing\Brush.h` | `src\shared\System\Drawing\Brush.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Drawing\Color.h` | `src\shared\System\Drawing\Color.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Drawing\DC.h` | `src\shared\System\Drawing\DC.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Drawing\Drawing.h` | `src\shared\System\Drawing\Drawing.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Drawing\Icon.h` | `src\shared\System\Drawing\Icon.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Drawing\Image.h` | `src\shared\System\Drawing\Image.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Drawing\Utility.h` | `src\shared\System\Drawing\Utility.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Drawing\WICImagingFactory.h` | `src\shared\System\Drawing\WICImagingFactory.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\IO\File.h` | `src\shared\System\IO\File.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\IO\IO.h` | `src\shared\System\IO\IO.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\IO\Path.h` | `src\shared\System\IO\Path.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\IO\PathContracts.h` | `src\shared\System\IO\PathContracts.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Security\Elevation.h` | `src\shared\System\Security\Elevation.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Security\Permission.h` | `src\shared\System\Security\Permission.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Text\Buffer.h` | `src\shared\System\Text\Buffer.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Text\Char.h` | `src\shared\System\Text\Char.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Text\Encoding.h` | `src\shared\System\Text\Encoding.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Text\Hash.h` | `src\shared\System\Text\Hash.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Text\string.h` | `src\shared\System\Text\string.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Text\StringBuffer.h` | `src\shared\System\Text\StringBuffer.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Text\Text.h` | `src\shared\System\Text\Text.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Text\TString.h` | `src\shared\System\Text\TString.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Windows\Registry.cpp` | `src\shared\System\Windows\Registry.cpp` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Windows\Registry.h` | `src\shared\System\Windows\Registry.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Windows\Window.h` | `src\shared\System\Windows\Window.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Windows\Windows.h` | `src\shared\System\Windows\Windows.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\shared\System\Windows\Forms\MessageBox.h` | `src\shared\System\Windows\Forms\MessageBox.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\tools\font\taraseo.sfd` | `src\tools\font\shell.sfd` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\tools\font\Taraseo.ttf` | `src\tools\font\Shell.ttf` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\tools\hash\hash.sln` | `src\tools\hash\hash.sln` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\tools\hash\hash\forms.cs` | `src\tools\hash\hash\forms.cs` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\tools\hash\hash\hash.cs` | `src\tools\hash\hash\hash.cs` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\tools\hash\hash\hash.csproj` | `src\tools\hash\hash\hash.csproj` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\tools\hash\hash\Program.cs` | `src\tools\hash\hash\Program.cs` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\tools\hash\publish\hash.exe` | `src\tools\hash\publish\hash.exe` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\tools\version\manifest.xml` | `src\tools\version\manifest.xml` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\tools\version\Resource.h` | `src\tools\version\Resource.h` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\tools\version\Taraseo.def` | `src\tools\version\Shell.def` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\tools\version\var.wxi` | `src\tools\version\var.wxi` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\tools\version\version.cmd` | `src\tools\version\version.cmd` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\tools\version\version.ps1` | `src\tools\version\version.ps1` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\Taraseo.sln` | `src\Shell.sln` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `templates\colors.shl` | `templates\colors.shl` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `templates\glyphs.shl` | `templates\glyphs.shl` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `templates\themes\blue.shl` | `templates\themes\blue.shl` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `templates\themes\gray.shl` | `templates\themes\gray.shl` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `templates\themes\green.shl` | `templates\themes\green.shl` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `templates\themes\yellow.shl` | `templates\themes\yellow.shl` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `templates\themes\images\blue.png` | `templates\themes\images\blue.png` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `templates\themes\images\colors.png` | `templates\themes\images\colors.png` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `templates\themes\images\columns.png` | `templates\themes\images\columns.png` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `templates\themes\images\font-brush-script.png` | `templates\themes\images\font-brush-script.png` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `templates\themes\images\font-fixedsys.png` | `templates\themes\images\font-fixedsys.png` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `templates\themes\images\font-segoe-script.png` | `templates\themes\images\font-segoe-script.png` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `templates\themes\images\gray.png` | `templates\themes\images\gray.png` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `templates\themes\images\green.png` | `templates\themes\images\green.png` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `templates\themes\images\yellow.png` | `templates\themes\images\yellow.png` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `scripts\build-x86-dll.ps1` | `scripts\build-x86-dll.ps1` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `scripts\check-menu-tree.ps1` | `scripts\check-menu-tree.ps1` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `scripts\check-snippets.ps1` | `scripts\check-snippets.ps1` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `scripts\check-titles.ps1` | `scripts\check-titles.ps1` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `scripts\make-app-package.ps1` | `scripts\make-app-package.ps1` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `scripts\make-portable.ps1` | `scripts\make-portable.ps1` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `scripts\repair-stale-registration.ps1` | `scripts\repair-stale-registration.ps1` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `scripts\repair-treatas-acl.ps1` | `scripts\repair-treatas-acl.ps1` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `scripts\update-shipped-bases.ps1` | `scripts\update-shipped-bases.ps1` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `scripts\update-shipped-hashes.ps1` | `scripts\update-shipped-hashes.ps1` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `scripts\update-snippet-hashes.ps1` | `scripts\update-snippet-hashes.ps1` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `scripts\update-translations.ps1` | `scripts\update-translations.ps1` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `packages\assets\logo-128.png` | `packages\assets\logo-128.png` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `packages\assets\logo-256.png` | `packages\assets\logo-256.png` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `packages\assets\logo-32.png` | `packages\assets\logo-32.png` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `packages\assets\logo-512.png` | `packages\assets\logo-512.png` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `packages\choco\taraseo.nuspec` | `packages\choco\nilesoft-shell.nuspec` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `packages\choco\tools\chocolateyinstall.ps1` | `packages\choco\tools\chocolateyinstall.ps1` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `packages\choco\tools\chocolateyuninstall.ps1` | `packages\choco\tools\chocolateyuninstall.ps1` | Copia | Adaptado / verificado | Fusionado y revisado en Fases 3-5 (renombrado a Taraseo / adaptación v1.0.0) |
| `src\settings\*` | `src\settings\*` | Copia | Adaptado / verificado | Integrado el 15 de diciembre de 2026 como `TaraseoApp.exe` usando Slint v1.18.1 bajo GNU GPLv3; renombrado a Taraseo (claves `HKCU\Software\Taraseo`, `%APPDATA%\Taraseo`, `%LOCALAPPDATA%\Taraseo`, URLs `HaggiTlahuisca/taraseo`), activos visuales integrados (`app.ico`, `logo-256.png`, `taraseo.ttf`), traducción `es\LC_MESSAGES\taraseo.po` adaptada y español como respaldo predeterminado. |

> **Nota general (Nilesoft Shell Pro):** las filas de `src\3rdparty\detours\` y de `src\shared\Library\detours-*` y `detours.h` no son de Nilesoft: pertenecen a Microsoft Detours (MIT, Copyright (c) Microsoft Corporation, ver `LICENSE-Detours`). Las filas de PlutoVG/PlutoVG Wrap y `plutosvg-*.lib` quedan marcadas como `Eliminado` por incompatibilidad FTL/AGPL-3.0; el dibujo de primitivas de UI que las sustituye (`GdiCanvas.h`) es código propio escrito con GDI+, y el rasterizado SVG se restauró mediante **ThorVG v1.1.4** (MIT, ver `LICENSE-ThorVG` y `ThorVGWrap.h`), por lo que `image.svg()`, `image.svgf()`, SVG inline y las definiciones SVG de `bin\imports\images.nss` vuelven a funcionar de forma nativa. Las pruebas previas de conversión de `images.nss` a capas de glifos en `Taraseo.ttf` quedan registradas como historial en la tabla de "Archivos de otros orígenes".
### Archivos de otros orígenes

| Archivo en este proyecto | Origen (URL/repo) | Licencia | Titular | Estado | Notas |
|---|---|---|---|---|---|
| `bin\imports\images.nss` (íconos derivados) | Nilesoft Shell Pro, `src\bin\imports\images.nss` | Adaptado (conversión a capas de glifos) | Nilesoft Shell Pro (MIT) | Adaptado; pendiente de verificación visual | Trazos expandidos con pathops; recortes `#fff`/`theme_WB` por diferencia booleana; `color3` fijo #808080. Lote en `workspace\files\scratch\lote_capas\`. |
| `shared\Resource\Taraseo.ttf` (restaurada desde `Taraseo_original.ttf`, 174 844 bytes) | Nilesoft Shell Pro, `src\shared\Resource\Taraseo.ttf` | Original (sin glifos extra) | Nilesoft Shell Pro (MIT) | Restaurada el 15 de diciembre de 2026; los íconos SVG usan ThorVG | Sustituye a la versión de 278 glifos, conservada como respaldo en `Taraseo_prueba_278.ttf`. |
| `src\3rdparty\thorvg\*` | https://github.com/thorvg/thorvg (v1.1.4) | MIT | ThorVG project | Integrado (estático CPU+SVG) | Sustituye a `plutosvg`. Incluye proyecto `vc\thorvg.vcxproj`, `vc\config.h`, puente C `vc\tvg_svg_render.cpp` y ajuste `#if !defined(TVG_STATIC) \|\| !defined(_MSC_VER)` en `tvgInitializer.cpp` para `operator new`/`delete`. |

| src\bin\imports\lang\es-MX.nss | Adaptado de src\bin\imports\lang\es-ES.nss (kevindeoz / Nilesoft Shell Pro) | MIT / AGPL-3.0-only | kevindeoz / Proyecto Taraseo | Activo (idioma predeterminado) | Traducción completa al español (México) sin *Title Case* (ASALE/AML/RAE/FundéuRAE); 120/120 claves loc.* cubiertas. |
| src\shared\Library\GdiCanvas.h, ThorVGWrap.h, packages\winget\Taraseo.Taraseo.yaml, packages\scoop\Taraseo.json, README.md, README_EN.md | Código y documentación originales del proyecto Taraseo | AGPL-3.0-only | Proyecto Taraseo | Activo | Archivos creados desde cero durante la fusión y estructuración de Taraseo v1.0.0. |
## Reglas de mantenimiento

1. **Al crear un archivo nuevo** que contenga material de terceros, añadir una fila en la tabla del repositorio de origen correspondiente antes de dar la tarea por terminada.
2. **Al adaptar un archivo** (modificación sustancial), anotar en "Notas" qué se cambió y por qué.
3. **Al eliminar un archivo**, cambiar el estado a "Eliminado" y conservar la fila para mantener el historial.
4. **Al incorporar un nuevo componente de terceros**, añadir una fila en "Archivos de licencia existentes" (indicando que el equipo debe colocar el archivo de licencia en `Licencias de terceros/`), una sección en "Repositorios de origen" y una fila en la tabla de archivos correspondiente. NO crear el archivo de licencia por cuenta propia.
5. **Cabeceras de archivo:** no es obligatorio añadir cabeceras de licencia en cada archivo fuente. El cumplimiento de MIT se cubre con los textos completos en `Licencias de terceros/` y este documento. Opcionalmente, en archivos tomados directamente de los repositorios de origen puede añadirse un comentario breve indicando procedencia y Copyright (c) Nilesoft.
6. **No borrar filas** salvo que el archivo nunca haya existido en el proyecto; en ese caso, corregir el error y anotarlo.
