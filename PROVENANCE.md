<!-- SPDX-FileCopyrightText: 2026 Haggi Tlahuisca -->
<!-- SPDX-License-Identifier: CC-BY-SA-4.0 -->

# Registro de procedencia de código (Provenance)

Este documento registra el origen, la licencia y la atribución de los componentes
de terceros incorporados o adaptados en **Taraseo**, así como los archivos
escritos desde cero exclusivamente para el proyecto.

## Licencia general del proyecto

- **Código fuente original de Taraseo:** `AGPL-3.0-only`, complementada por los términos adicionales de la Sección 7 detallados en [ADDITIONAL_TERMS.md](ADDITIONAL_TERMS.md).
- **Texto oficial de la licencia:** [LICENSE](LICENSE) en la raíz del repositorio.
- **Documentación y material visual original:** `CC-BY-SA-4.0`, conforme a la lista exacta en [ADDITIONAL_TERMS.md](ADDITIONAL_TERMS.md) y [REUSE.toml](REUSE.toml).

## Licencias de terceros

Los textos completos de las licencias de terceros se conservan en la carpeta
`Licencias de terceros/` en la raíz del repositorio.

| Componente | Licencia | Titular de derechos | Archivo de licencia |
|---|---|---|---|
| Nilesoft Shell (original) | MIT | Nilesoft | `Licencias de terceros/LICENSE-Shell` |
| Nilesoft Shell Pro (fork) | MIT | Nilesoft | `Licencias de terceros/LICENSE-Shell-pro` |
| Microsoft Detours | MIT | Microsoft Corporation | `Licencias de terceros/LICENSE-Detours` |
| doctest | MIT | Viktor Kirilov | `Licencias de terceros/LICENSE-doctest` |
| nlohmann/json | MIT | Niels Lohmann | `Licencias de terceros/LICENSE-nlohmann` |
| RubicBG (snippets) | CC0 1.0 Universal | RubicBG (ver texto de la licencia) | `Licencias de terceros/LICENSE-rubicbg` |
| ThorVG (v1.1.4) | MIT | ThorVG project | `Licencias de terceros/LICENSE-ThorVG` |
| Slint (v1.18.1) | GPL-3.0-only | SixtyFPS GmbH | `Licencias de terceros/LICENSE-Slint` |
| Microsoft Fluent UI System Icons | MIT | Microsoft Corporation | `Licencias de terceros/LICENSE-fluentui-system-icons` |
| stb (`stb_image_write.h`) | MIT / Dominio público | Sean Barrett | `Licencias de terceros/LICENSE-stb` |

> Nota sobre herramientas de compilación: **WiX Toolset** (`wix.exe` / `WixToolset.Sdk`) se utiliza exclusivamente como herramienta externa en tiempo de compilación para empaquetar el `.msi`. El repositorio y el instalador no incluyen código, plantillas ni íconos de `WixUI` (`MS-RL`), pues la interfaz del asistente (`src\setup\wix\ui.wxi`) y sus gráficos (`src\setup\wix\res\Taraseo_*`) son originales de Taraseo bajo `AGPL-3.0-only`.

> Nota: `LICENSE-Shell` y `LICENSE-Shell-pro` contienen el aviso `Copyright (c) Nilesoft`
> bajo licencia MIT y se conservan por separado para mantener la trazabilidad de
> ambos repositorios de origen.

## Repositorios de origen

### 1. Nilesoft Shell (proyecto base original)

- **URL:** https://github.com/moudey/Shell
- **Licencia:** MIT (`Copyright (c) Nilesoft`)
- **Licencia en este proyecto:** `Licencias de terceros/LICENSE-Shell`

### 2. Nilesoft Shell Pro (fork base)

- **URL:** https://github.com/NilesoftShellPro/Shell
- **Licencia:** MIT (`Copyright (c) Nilesoft`)
- **Licencia en este proyecto:** `Licencias de terceros/LICENSE-Shell-pro`
- **Versión de referencia:** 2.3.3

### 3. RubicBG (colección de snippets)

- **URL:** https://github.com/RubicBG/Nilesoft-Shell-Snippets
- **Licencia original:** CC0 1.0 Universal
- **Licencia en este proyecto:** `Licencias de terceros/LICENSE-rubicbg` y `src\bin\snippets\rubicbg\LICENSE.txt`

### 4. ThorVG

- **URL:** https://github.com/thorvg/thorvg
- **Licencia:** MIT (`Copyright (c) 2020 - 2026 ThorVG project`)
- **Licencia en este proyecto:** `Licencias de terceros/LICENSE-ThorVG`
- **Versión de referencia:** v1.1.4 (integrado en `src\3rdparty\thorvg\` y compilado como biblioteca estática CPU + SVG mediante `src\3rdparty\thorvg\vc\thorvg.vcxproj`)

### 5. Slint

- **URL:** https://github.com/slint-ui/slint
- **Licencia:** `GPL-3.0-only` (GNU General Public License v3.0, compatible con `AGPL-3.0-only` mediante la Sección 13 de ambas licencias)
- **Licencia en este proyecto:** `Licencias de terceros/LICENSE-Slint`
- **Versión de referencia:** v1.18.1 (enlazado estáticamente desde código fuente en `src\settings\cmake\SlintFromSource.cmake`)
- **Nota de empaquetado:** al publicar binarios compilados de `TaraseoApp.exe`, conviene inventariar también las licencias de los crates de Rust enlazados estáticamente junto con Slint (por ejemplo mediante `cargo license`) y conservar el inventario en `Licencias de terceros/`.

### 6. Microsoft Detours

- **URL:** https://github.com/microsoft/Detours
- **Licencia:** MIT (`Copyright (c) Microsoft Corporation`)
- **Licencia en este proyecto:** `Licencias de terceros/LICENSE-Detours`

### 7. Microsoft Fluent UI System Icons

- **URL:** https://github.com/microsoft/fluentui-system-icons
- **Licencia:** MIT (`Copyright (c) 2020 Microsoft Corporation`)
- **Licencia en este proyecto:** `Licencias de terceros/LICENSE-fluentui-system-icons`
- **Uso en el proyecto:** 35 íconos vectoriales SVG de la interfaz gráfica en `src\settings\ui\icons\`.

### 8. stb (`stb_image_write.h`)

- **URL:** https://github.com/nothings/stb
- **Licencia:** MIT / Dominio público (`Copyright (c) 2017 Sean Barrett`)
- **Licencia en este proyecto:** `Licencias de terceros/LICENSE-stb`
- **Uso en el proyecto:** cabecera `src\dll\src\Include\stb_image_write.h` para exportación de imágenes PNG.

---

## Registro de archivos incorporados

### Fragmentos incluidos (`src\bin\snippets\`)

- Los **13 fragmentos** en `src\bin\snippets\*.nss` (y su catálogo `src\bin\snippets\catalog.json`) derivan de los fragmentos incluidos en **Nilesoft Shell Pro** (`MIT`, `Licencias de terceros/LICENSE-Shell-pro`), adaptados y traducidos al español para Taraseo conservando su atribución y licencia **MIT** original (no forman parte del régimen exclusivo `AGPL-3.0-only` + `ADDITIONAL_TERMS.md` de los archivos creados desde cero).
- Los **16 fragmentos** dentro de `src\bin\snippets\rubicbg\` corresponden a copias directas de la colección original de **RubicBG** (`Nilesoft-Shell-Snippets`) bajo **CC0 1.0 Universal** (`Licencias de terceros/LICENSE-rubicbg` y `src\bin\snippets\rubicbg\LICENSE.txt`).

| Archivo en este proyecto | Origen | Licencia | Notas |
|---|---|---|---|
| `src\bin\snippets\admin-terminal-here.nss` | Nilesoft Shell Pro (`MIT`) | MIT | Adaptado y traducido al español conservando atribución MIT original |
| `src\bin\snippets\catalog.json` | Nilesoft Shell Pro (`MIT`) | MIT | Catálogo y hashes SHA-256 de los 13 fragmentos adaptados |
| `src\bin\snippets\compress-zip.nss` | Nilesoft Shell Pro (`MIT`) | MIT | Adaptado y traducido al español conservando atribución MIT original |
| `src\bin\snippets\copy-file-contents.nss` | Nilesoft Shell Pro (`MIT`) | MIT | Adaptado y traducido al español conservando atribución MIT original |
| `src\bin\snippets\copy-file-hash.nss` | Nilesoft Shell Pro (`MIT`) | MIT | Adaptado y traducido al español conservando atribución MIT original |
| `src\bin\snippets\copy-folder-tree.nss` | Nilesoft Shell Pro (`MIT`) | MIT | Adaptado y traducido al español conservando atribución MIT original |
| `src\bin\snippets\create-gitignore.nss` | Nilesoft Shell Pro (`MIT`) | MIT | Adaptado y traducido al español conservando atribución MIT original |
| `src\bin\snippets\extract-zip-here.nss` | Nilesoft Shell Pro (`MIT`) | MIT | Adaptado y traducido al español conservando atribución MIT original |
| `src\bin\snippets\quick-tools.nss` | Nilesoft Shell Pro (`MIT`) | MIT | Adaptado y traducido al español conservando atribución MIT original |
| `src\bin\snippets\run-with-arguments.nss` | Nilesoft Shell Pro (`MIT`) | MIT | Adaptado y traducido al español conservando atribución MIT original |
| `src\bin\snippets\sevenzip-each.nss` | Nilesoft Shell Pro (`MIT`) | MIT | Adaptado y traducido al español conservando atribución MIT original |
| `src\bin\snippets\terminal-new-tab.nss` | Nilesoft Shell Pro (`MIT`) | MIT | Adaptado y traducido al español conservando atribución MIT original |
| `src\bin\snippets\unblock-files.nss` | Nilesoft Shell Pro (`MIT`) | MIT | Adaptado y traducido al español conservando atribución MIT original |
| `src\bin\snippets\virustotal-lookup.nss` | Nilesoft Shell Pro (`MIT`) | MIT | Adaptado y traducido al español conservando atribución MIT original |
| `src\bin\snippets\rubicbg\catalog.json` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Catálogo de fragmentos de RubicBG conservados |
| `src\bin\snippets\rubicbg\LICENSE.txt` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Texto de licencia CC0 1.0 Universal |
| `src\bin\snippets\rubicbg\rubicbg-auto-shorten-long-names.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |
| `src\bin\snippets\rubicbg\rubicbg-copy-name-list.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |
| `src\bin\snippets\rubicbg\rubicbg-copy-url-from-shortcut.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |
| `src\bin\snippets\rubicbg\rubicbg-create-shortcuts.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |
| `src\bin\snippets\rubicbg\rubicbg-dropbox-menu.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |
| `src\bin\snippets\rubicbg\rubicbg-everything-search.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |
| `src\bin\snippets\rubicbg\rubicbg-hide-7zip-menu.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |
| `src\bin\snippets\rubicbg\rubicbg-hide-dropbox-modern-items.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |
| `src\bin\snippets\rubicbg\rubicbg-hide-nanazip-menu.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |
| `src\bin\snippets\rubicbg\rubicbg-keyboard-shortcut-hints.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |
| `src\bin\snippets\rubicbg\rubicbg-onedrive-menu.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |
| `src\bin\snippets\rubicbg\rubicbg-open-with-menu.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |
| `src\bin\snippets\rubicbg\rubicbg-play-in-mpc-be.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |
| `src\bin\snippets\rubicbg\rubicbg-save-clipboard-image.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |
| `src\bin\snippets\rubicbg\rubicbg-send-to-extras.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |
| `src\bin\snippets\rubicbg\rubicbg-windows-version-taskbar.nss` | RubicBG (`Nilesoft-Shell-Snippets`) | CC0-1.0 | Fragmento de RubicBG |

### Microsoft Detours (`MIT`)

| Archivo en este proyecto | Origen | Licencia | Notas |
|---|---|---|---|
| `src\3rdparty\detours\*` | Microsoft Detours | MIT | Código fuente y proyectos de Microsoft Detours |
| `src\shared\Library\detours.h` | Microsoft Detours | MIT | Cabecera de Microsoft Detours |
| `src\shared\Library\detours-x64.lib` | Microsoft Detours | MIT | Biblioteca estática x64 |
| `src\shared\Library\detours-x86.lib` | Microsoft Detours | MIT | Biblioteca estática x86 |
| `src\shared\Library\detours-arm64.lib` | Microsoft Detours | MIT | Biblioteca estática ARM64 |

### ThorVG v1.1.4 (`MIT`)

| Archivo en este proyecto | Origen | Licencia | Notas |
|---|---|---|---|
| `src\3rdparty\thorvg\*` | https://github.com/thorvg/thorvg (v1.1.4) | MIT | Motor de renderizado vectorial CPU + SVG con ajuste `#if !defined(TVG_STATIC) \|\| !defined(_MSC_VER)` en `tvgInitializer.cpp` |
| `src\shared\Library\thorvg-x64.lib` | ThorVG v1.1.4 | MIT | Biblioteca estática x64 (`/MT`, `/guard:cf`) |
| `src\shared\Library\thorvg-x86.lib` | ThorVG v1.1.4 | MIT | Biblioteca estática x86 (`/MT`, `/guard:cf`) |
| `src\shared\Library\thorvg-arm64.lib` | ThorVG v1.1.4 | MIT | Biblioteca estática ARM64 (`/MT`, `/guard:cf`) |

### Archivos tomados y adaptados de Nilesoft Shell Pro (`MIT`)

| Archivo en este proyecto | Archivo en el repositorio de origen | Estado | Notas |
|---|---|---|---|
| `src\bin\taraseo.nss` | `src\bin\shell.nss` | Adaptado | Renombrado y configurado en español (`es-MX.nss`) para Taraseo |
| `src\bin\imports\develop.nss` | `src\bin\imports\develop.nss` | Adaptado | Traducido y adaptado para Taraseo |
| `src\bin\imports\file-manage.nss` | `src\bin\imports\file-manage.nss` | Adaptado | Adaptado y depurado de duplicados para Taraseo |
| `src\bin\imports\goto.nss` | `src\bin\imports\goto.nss` | Adaptado | Adaptado y depurado de duplicados para Taraseo |
| `src\bin\imports\images.nss` | `src\bin\imports\images.nss` | Adaptado | Definiciones SVG renderizadas con ThorVG |
| `src\bin\imports\modify.nss` | `src\bin\imports\modify.nss` | Adaptado | Oculta duplicados nativos de Windows y reorganiza entradas del sistema |
| `src\bin\imports\taskbar.nss` | `src\bin\imports\taskbar.nss` | Adaptado | Adaptado y depurado de duplicados para Taraseo |
| `src\bin\imports\theme.nss` | `src\bin\imports\theme.nss` | Adaptado | Tema visual predeterminado de Taraseo |
| `src\bin\imports\lang\ar.nss` | `src\bin\imports\lang\ar.nss` | Adaptado | Módulo de idioma opcional |
| `src\bin\imports\lang\de-DE.nss` | `src\bin\imports\lang\de-DE.nss` | Adaptado | Módulo de idioma opcional |
| `src\bin\imports\lang\en.nss` | `src\bin\imports\lang\en.nss` | Adaptado | Módulo de idioma inglés actualizado para Taraseo |
| `src\bin\imports\lang\es-MX.nss` | `src\bin\imports\lang\es-ES.nss` (kevindeoz) | Adaptado | Traducción completa al español (México), idioma predeterminado de Taraseo |
| `src\bin\imports\lang\it.nss` | `src\bin\imports\lang\it.nss` | Adaptado | Módulo de idioma opcional |
| `src\bin\imports\lang\ja.nss` | `src\bin\imports\lang\ja.nss` | Adaptado | Módulo de idioma opcional |
| `src\bin\imports\lang\ko.nss` | `src\bin\imports\lang\ko.nss` | Adaptado | Módulo de idioma opcional |
| `src\bin\imports\lang\nl.nss` | `src\bin\imports\lang\nl.nss` | Adaptado | Módulo de idioma opcional |
| `src\bin\imports\lang\no.nss` | `src\bin\imports\lang\no.nss` | Adaptado | Módulo de idioma opcional |
| `src\bin\imports\lang\pt-BR.nss` | `src\bin\imports\lang\pt-BR.nss` | Adaptado | Módulo de idioma opcional |
| `src\bin\imports\lang\ro.nss` | `src\bin\imports\lang\ro.nss` | Adaptado | Módulo de idioma opcional |
| `src\bin\imports\lang\ru.nss` | `src\bin\imports\lang\ru.nss` | Adaptado | Módulo de idioma opcional |
| `src\bin\imports\lang\sl.nss` | `src\bin\imports\lang\sl.nss` | Adaptado | Módulo de idioma opcional |
| `src\bin\imports\lang\tr.nss` | `src\bin\imports\lang\tr.nss` | Adaptado | Módulo de idioma opcional |
| `src\bin\imports\lang\uk.nss` | `src\bin\imports\lang\uk.nss` | Adaptado | Módulo de idioma opcional |
| `src\bin\imports\lang\zh-CN.nss` | `src\bin\imports\lang\zh-CN.nss` | Adaptado | Módulo de idioma opcional |
| `src\bin\imports\lang\zh-TW.nss` | `src\bin\imports\lang\zh-TW.nss` | Adaptado | Módulo de idioma opcional |
| `src\dll\Taraseo.vcxproj` | `src\dll\Shell.vcxproj` | Adaptado | Renombrado a `Taraseo.vcxproj`; `TargetName` = `Taraseo` |
| `src\dll\Taraseo.vcxproj.filters` | `src\dll\Shell.vcxproj.filters` | Adaptado | Renombrado y actualizado para Taraseo |
| `src\dll\Taraseo.vcxproj.user` | `src\dll\Shell.vcxproj.user` | Adaptado | Renombrado para Taraseo |
| `src\dll\src\ContextMenu.cpp` | `src\dll\src\ContextMenu.cpp` | Adaptado | Integración de GDI+ (`GdiCanvas.h`) y ThorVG |
| `src\dll\src\dija.h` | `src\dll\src\dija.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Initializer.cpp` | `src\dll\src\Initializer.cpp` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Main.cpp` | `src\dll\src\Main.cpp` | Adaptado | Enlazado con ThorVG y renombrado a Taraseo |
| `src\dll\src\MenuTree.cpp` | `src\dll\src\MenuTree.cpp` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\pch.h` | `src\dll\src\pch.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Selections.cpp` | `src\dll\src\Selections.cpp` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Taraseo.def` | `src\dll\src\Shell.def` | Adaptado | Renombrado a `Taraseo.def` |
| `src\dll\src\Warm.cpp` | `src\dll\src\Warm.cpp` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\ArrayExpression.cpp` | `src\dll\src\Expression\ArrayExpression.cpp` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\ArrayExpression.h` | `src\dll\src\Expression\ArrayExpression.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\Constants.h` | `src\dll\src\Expression\Constants.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\Context.cpp` | `src\dll\src\Expression\Context.cpp` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\Context.h` | `src\dll\src\Expression\Context.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\Expression.cpp` | `src\dll\src\Expression\Expression.cpp` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\Expression.h` | `src\dll\src\Expression\Expression.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\ExpressionType.h` | `src\dll\src\Expression\ExpressionType.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\FuncExpression.cpp` | `src\dll\src\Expression\FuncExpression.cpp` | Adaptado | Soporte SVG con ThorVG y adaptación a Taraseo |
| `src\dll\src\Expression\IdentExpression.h` | `src\dll\src\Expression\IdentExpression.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\LiteralExpression.h` | `src\dll\src\Expression\LiteralExpression.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\OperatorExpression.cpp` | `src\dll\src\Expression\OperatorExpression.cpp` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\OperatorExpression.h` | `src\dll\src\Expression\OperatorExpression.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\Scope.cpp` | `src\dll\src\Expression\Scope.cpp` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\Scope.h` | `src\dll\src\Expression\Scope.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\StatementExpression.h` | `src\dll\src\Expression\StatementExpression.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Expression\Variable.h` | `src\dll\src\Expression\Variable.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\AppxManifest.h` | `src\dll\src\Include\AppxManifest.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\Cache.h` | `src\dll\src\Include\Cache.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\ContextMenu.h` | `src\dll\src\Include\ContextMenu.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\Exception.h` | `src\dll\src\Include\Exception.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\FileSystemObjects.h` | `src\dll\src\Include\FileSystemObjects.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\FindPattern.h` | `src\dll\src\Include\FindPattern.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\Hooker.h` | `src\dll\src\Include\Hooker.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\IdNames.h` | `src\dll\src\Include\IdNames.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\IndexOf.h` | `src\dll\src\Include\IndexOf.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\Initializer.h` | `src\dll\src\Include\Initializer.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\Keyboard.h` | `src\dll\src\Include\Keyboard.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\Menu.h` | `src\dll\src\Include\Menu.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\MenuItem.h` | `src\dll\src\Include\MenuItem.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\MenuPlacement.h` | `src\dll\src\Include\MenuPlacement.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\NewItem.h` | `src\dll\src\Include\NewItem.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\NssFunctions.h` | `src\dll\src\Include\NssFunctions.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\OwnerDrawColors.h` | `src\dll\src\Include\OwnerDrawColors.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\RecycleBin.h` | `src\dll\src\Include\RecycleBin.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\Selections.h` | `src\dll\src\Include\Selections.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\stb_image_write.h` | `src\dll\src\Include\stb_image_write.h` | Adaptado | Licencia MIT (`Copyright (c) 2017 Sean Barrett`, texto en cabecera del archivo); función renombrada a `stbi_write_png_w` |
| `src\dll\src\Include\Styles.h` | `src\dll\src\Include\Styles.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\targetver.h` | `src\dll\src\Include\targetver.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\TaskbarOrigin.h` | `src\dll\src\Include\TaskbarOrigin.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\Theme.h` | `src\dll\src\Include\Theme.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\Tip.h` | `src\dll\src\Include\Tip.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\UTheme.h` | `src\dll\src\Include\UTheme.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\Warm.h` | `src\dll\src\Include\Warm.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\win32_hook.h` | `src\dll\src\Include\win32_hook.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Include\WindowThread.h` | `src\dll\src\Include\WindowThread.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Parser\Ident.h` | `src\dll\src\Parser\Ident.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Parser\IdentHash.h` | `src\dll\src\Parser\IdentHash.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Parser\Lexer.cpp` | `src\dll\src\Parser\Lexer.cpp` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Parser\Lexer.h` | `src\dll\src\Parser\Lexer.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Parser\Parser.cpp` | `src\dll\src\Parser\Parser.cpp` | Adaptado | Idioma de respaldo predeterminado `es-MX.nss` y mensajes en español |
| `src\dll\src\Parser\Parser.h` | `src\dll\src\Parser\Parser.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Parser\Properties.cpp` | `src\dll\src\Parser\Properties.cpp` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Parser\Token.h` | `src\dll\src\Parser\Token.h` | Adaptado | Adaptado para Taraseo |
| `src\dll\src\Parser\Verification.cpp` | `src\dll\src\Parser\Verification.cpp` | Adaptado | Adaptado para Taraseo |
| `src\exe\exe.vcxproj` | `src\exe\exe.vcxproj` | Adaptado | `TargetName` = `Taraseo` |
| `src\exe\exe.vcxproj.filters` | `src\exe\exe.vcxproj.filters` | Adaptado | Adaptado para Taraseo |
| `src\exe\exe.vcxproj.user` | `src\exe\exe.vcxproj.user` | Adaptado | Adaptado para Taraseo |
| `src\exe\src\Control.h` | `src\exe\src\Control.h` | Adaptado | Adaptado para Taraseo |
| `src\exe\src\Main.cpp` | `src\exe\src\Main.cpp` | Adaptado | Identidad visual, idioma español y activación por defecto del menú contextual completo |
| `src\setup\build.cmd` | `src\setup\build.cmd` | Adaptado | Empaquetado MSI de Taraseo |
| `src\setup\ca\ca.def` | `src\setup\ca\ca.def` | Adaptado | Exporta `CheckPreviousInstalls` |
| `src\setup\ca\ca.vcxproj` | `src\setup\ca\ca.vcxproj` | Adaptado | Adaptado para Taraseo |
| `src\setup\ca\ca.vcxproj.user` | `src\setup\ca\ca.vcxproj.user` | Adaptado | Adaptado para Taraseo |
| `src\setup\ca\dllmain.cpp` | `src\setup\ca\dllmain.cpp` | Adaptado | Detección y desinstalación opcional de instalaciones previas |
| `src\setup\wix\setup.wixproj` | `src\setup\wix\setup.wixproj` | Adaptado | Proyecto WiX v5 de Taraseo |
| `src\setup\wix\setup.wxs` | `src\setup\wix\setup.wxs` | Adaptado | Instalador MSI propio de Taraseo |
| `src\setup\wix\var.wxi` | `src\setup\wix\var.wxi` | Adaptado | Versión 1.0.0 de Taraseo |
| `src\shared\ConfigCheck.h` | `src\shared\ConfigCheck.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\ConfigLocation.h` | `src\shared\ConfigLocation.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\ConfigUpgrade.h` | `src\shared\ConfigUpgrade.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\FileSystemObjects.h` | `src\shared\FileSystemObjects.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\Globals.h` | `src\shared\Globals.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\RegistryConfig.h` | `src\shared\RegistryConfig.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\Resource.h` | `src\shared\Resource.h` | Adaptado | Versión y recursos de Taraseo |
| `src\shared\shared.vcxitems` | `src\shared\shared.vcxitems` | Adaptado | Incluye `GdiCanvas.h` y `ThorVGWrap.h` |
| `src\shared\shared.vcxitems.filters` | `src\shared\shared.vcxitems.filters` | Adaptado | Adaptado para Taraseo |
| `src\shared\shared.vcxitems.user` | `src\shared\shared.vcxitems.user` | Adaptado | Adaptado para Taraseo |
| `src\shared\ShippedConfigHashes.inc` | `src\shared\ShippedConfigHashes.inc` | Adaptado | Adaptado para Taraseo |
| `src\shared\System.h` | `src\shared\System.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\targetver.h` | `src\shared\targetver.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\Resource\manifest.txt` | `src\shared\Resource\manifest.txt` | Adaptado | Adaptado para Taraseo |
| `src\shared\Resource\manifest.xml` | `src\shared\Resource\manifest.xml` | Adaptado | Adaptado para Taraseo |
| `src\shared\Resource\Taraseo.rc` | `src\shared\Resource\Shell.rc` | Adaptado | Recursos y cadenas en español (México, UTF-8) |
| `src\shared\Resource\Taraseo.ttf` | `src\shared\Resource\Shell.ttf` | Adaptado | Fuente de glifos de interfaz |
| `src\shared\System\auto_ptr.h` | `src\shared\System\auto_ptr.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\CommandLine.h` | `src\shared\System\CommandLine.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\DLL.h` | `src\shared\System\DLL.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Environment.h` | `src\shared\System\Environment.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Exception.h` | `src\shared\System\Exception.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Int.h` | `src\shared\System\Int.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Log.cpp` | `src\shared\System\Log.cpp` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Log.h` | `src\shared\System\Log.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\MemoryManager.h` | `src\shared\System\MemoryManager.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Object.h` | `src\shared\System\Object.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Collections\Array.h` | `src\shared\System\Collections\Array.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Collections\List.h` | `src\shared\System\Collections\List.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Collections\LList.h` | `src\shared\System\Collections\LList.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Collections\StringList.h` | `src\shared\System\Collections\StringList.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Diagnostics\Process.h` | `src\shared\System\Diagnostics\Process.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Diagnostics\Taraseo.h` | `src\shared\System\Diagnostics\Shell.h` | Adaptado | Renombrado a `Taraseo.h` |
| `src\shared\System\Diagnostics\Thread.h` | `src\shared\System\Diagnostics\Thread.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Drawing\Bitmap.h` | `src\shared\System\Drawing\Bitmap.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Drawing\Brush.h` | `src\shared\System\Drawing\Brush.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Drawing\Color.h` | `src\shared\System\Drawing\Color.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Drawing\DC.h` | `src\shared\System\Drawing\DC.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Drawing\Drawing.h` | `src\shared\System\Drawing\Drawing.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Drawing\Icon.h` | `src\shared\System\Drawing\Icon.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Drawing\Image.h` | `src\shared\System\Drawing\Image.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Drawing\Utility.h` | `src\shared\System\Drawing\Utility.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Drawing\WICImagingFactory.h` | `src\shared\System\Drawing\WICImagingFactory.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\IO\File.h` | `src\shared\System\IO\File.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\IO\IO.h` | `src\shared\System\IO\IO.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\IO\Path.h` | `src\shared\System\IO\Path.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\IO\PathContracts.h` | `src\shared\System\IO\PathContracts.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Security\Elevation.h` | `src\shared\System\Security\Elevation.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Security\Permission.h` | `src\shared\System\Security\Permission.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Text\Buffer.h` | `src\shared\System\Text\Buffer.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Text\Char.h` | `src\shared\System\Text\Char.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Text\Encoding.h` | `src\shared\System\Text\Encoding.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Text\Hash.h` | `src\shared\System\Text\Hash.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Text\string.h` | `src\shared\System\Text\string.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Text\StringBuffer.h` | `src\shared\System\Text\StringBuffer.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Text\Text.h` | `src\shared\System\Text\Text.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Text\TString.h` | `src\shared\System\Text\TString.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Windows\Registry.cpp` | `src\shared\System\Windows\Registry.cpp` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Windows\Registry.h` | `src\shared\System\Windows\Registry.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Windows\Window.h` | `src\shared\System\Windows\Window.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Windows\Windows.h` | `src\shared\System\Windows\Windows.h` | Adaptado | Adaptado para Taraseo |
| `src\shared\System\Windows\Forms\MessageBox.h` | `src\shared\System\Windows\Forms\MessageBox.h` | Adaptado | Adaptado para Taraseo |
| `src\tools\font\taraseo.sfd` | `src\tools\font\shell.sfd` | Adaptado | Renombrado para Taraseo |
| `src\tools\font\Taraseo.ttf` | `src\tools\font\Shell.ttf` | Adaptado | Renombrado para Taraseo |
| `src\tools\hash\hash.sln` | `src\tools\hash\hash.sln` | Adaptado | Utilidad auxiliar de hashes |
| `src\tools\hash\hash\forms.cs` | `src\tools\hash\hash\forms.cs` | Adaptado | Utilidad auxiliar de hashes |
| `src\tools\hash\hash\hash.cs` | `src\tools\hash\hash\hash.cs` | Adaptado | Utilidad auxiliar de hashes |
| `src\tools\hash\hash\hash.csproj` | `src\tools\hash\hash\hash.csproj` | Adaptado | Utilidad auxiliar de hashes |
| `src\tools\hash\hash\Program.cs` | `src\tools\hash\hash\Program.cs` | Adaptado | Utilidad auxiliar de hashes |
| `src\tools\hash\publish\hash.exe` | `src\tools\hash\publish\hash.exe` | Adaptado | Utilidad auxiliar de hashes |
| `src\tools\version\manifest.xml` | `src\tools\version\manifest.xml` | Adaptado | Utilidad de versionado |
| `src\tools\version\Resource.h` | `src\tools\version\Resource.h` | Adaptado | Utilidad de versionado |
| `src\tools\version\Taraseo.def` | `src\tools\version\Shell.def` | Adaptado | Renombrado para Taraseo |
| `src\tools\version\var.wxi` | `src\tools\version\var.wxi` | Adaptado | Utilidad de versionado |
| `src\tools\version\version.cmd` | `src\tools\version\version.cmd` | Adaptado | Utilidad de versionado |
| `src\tools\version\version.ps1` | `src\tools\version\version.ps1` | Adaptado | Utilidad de versionado |
| `src\Taraseo.sln` | `src\Shell.sln` | Adaptado | Solución principal de Taraseo |
| `templates\colors.shl` | `templates\colors.shl` | Adaptado | Plantilla de colores |
| `templates\glyphs.shl` | `templates\glyphs.shl` | Adaptado | Plantilla de glifos |
| `templates\themes\blue.shl` | `templates\themes\blue.shl` | Adaptado | Plantilla de tema |
| `templates\themes\gray.shl` | `templates\themes\gray.shl` | Adaptado | Plantilla de tema |
| `templates\themes\green.shl` | `templates\themes\green.shl` | Adaptado | Plantilla de tema |
| `templates\themes\yellow.shl` | `templates\themes\yellow.shl` | Adaptado | Plantilla de tema |
| `scripts\build-x86-dll.ps1` | `scripts\build-x86-dll.ps1` | Adaptado | Compilación de `taraseo.x86.dll` |
| `scripts\check-menu-tree.ps1` | `scripts\check-menu-tree.ps1` | Adaptado | Verificación de árbol de menús |
| `scripts\check-snippets.ps1` | `scripts\check-snippets.ps1` | Adaptado | Verificación de fragmentos |
| `scripts\check-titles.ps1` | `scripts\check-titles.ps1` | Adaptado | Verificación de títulos |
| `scripts\make-app-package.ps1` | `scripts\make-app-package.ps1` | Adaptado | Empaquetado de actualización de la aplicación |
| `scripts\make-portable.ps1` | `scripts\make-portable.ps1` | Adaptado | Empaquetado de la versión portable ZIP |
| `scripts\repair-stale-registration.ps1` | `scripts\repair-stale-registration.ps1` | Adaptado | Reparación de registros antiguos |
| `scripts\repair-treatas-acl.ps1` | `scripts\repair-treatas-acl.ps1` | Adaptado | Reparación de permisos de TreatAs |
| `scripts\update-shipped-bases.ps1` | `scripts\update-shipped-bases.ps1` | Adaptado | Mantenimiento de configuraciones base |
| `scripts\update-shipped-hashes.ps1` | `scripts\update-shipped-hashes.ps1` | Adaptado | Mantenimiento de hashes de configuración |
| `scripts\update-snippet-hashes.ps1` | `scripts\update-snippet-hashes.ps1` | Adaptado | Mantenimiento de hashes de fragmentos |
| `scripts\update-translations.ps1` | `scripts\update-translations.ps1` | Adaptado | Actualización de catálogos de traducción |
| `packages\choco\taraseo.nuspec` | `packages\choco\nilesoft-shell.nuspec` | Adaptado | Manifiesto base de Chocolatey |
| `packages\choco\tools\chocolateyinstall.ps1` | `packages\choco\tools\chocolateyinstall.ps1` | Adaptado | Script base de instalación para Chocolatey |
| `packages\choco\tools\chocolateyuninstall.ps1` | `packages\choco\tools\chocolateyuninstall.ps1` | Adaptado | Script base de desinstalación para Chocolatey |
| `src\settings\*` | `src\settings\*` | Adaptado | Aplicación gráfica `TaraseoApp.exe` con Slint v1.18.1 (`GPL-3.0-only`), doctest (MIT), nlohmann/json (MIT) y Fluent UI System Icons (MIT); adaptada a Taraseo y al español (`es-MX.nss`) |

### Archivos originales de código y configuración (`AGPL-3.0-only` + `ADDITIONAL_TERMS.md`)

| Archivo en este proyecto | Licencia | Titular | Descripción |
|---|---|---|---|
| `ADDITIONAL_TERMS.md` | AGPL-3.0-only | Haggi Tlahuisca | Aviso de copyright, términos adicionales (Sección 7) y alcance de licencias |
| `src\shared\Library\GdiCanvas.h` | AGPL-3.0-only | Haggi Tlahuisca | Lienzo de dibujo nativo basado en GDI+ para primitivas de interfaz |
| `src\shared\Library\ThorVGWrap.h` | AGPL-3.0-only | Haggi Tlahuisca | Envoltorio C++ y puente C (`__cdecl`) para rasterizado SVG con ThorVG |
| `src\3rdparty\thorvg\vc\config.h` | AGPL-3.0-only | Haggi Tlahuisca | Configuración mínima estática (CPU + SVG) de ThorVG para Taraseo |
| `src\3rdparty\thorvg\vc\tvg_svg_render.cpp` | AGPL-3.0-only | Haggi Tlahuisca | Puente C (`__cdecl`) de renderizado SVG con ThorVG |
| `src\3rdparty\thorvg\vc\thorvg.vcxproj` | AGPL-3.0-only | Haggi Tlahuisca | Proyecto MSVC para compilar bibliotecas estáticas de ThorVG |
| `src\bin\imports\tha.nss` | AGPL-3.0-only | Haggi Tlahuisca | Taraseo Herramientas de Administración (THA): terminal unificada, utilidades, sesión/energía y ajustes de Windows con puntos de restauración |
| `src\bin\imports\new.nss` | AGPL-3.0-only | Haggi Tlahuisca | Menú «Nuevo» unificado de carpetas y archivos vacíos con cambio de nombre inmediato |
| `src\bin\imports\clipboard.nss` | AGPL-3.0-only | Haggi Tlahuisca | Menú unificado de portapapeles (enlace simbólico y copiar ruta) |
| `src\setup\wix\ui.wxi` | AGPL-3.0-only | Haggi Tlahuisca | Asistente de instalación MSI en español escrito desde cero para Taraseo (sin componentes de `WixUI`) |
| `.github\workflows\build.yml` | AGPL-3.0-only | Haggi Tlahuisca | Flujo de compilación y empaquetado automático en GitHub Actions |
| `packages\winget\Taraseo.Taraseo.yaml` | AGPL-3.0-only | Haggi Tlahuisca | Manifiesto base de WinGet |
| `packages\scoop\Taraseo.json` | AGPL-3.0-only | Haggi Tlahuisca | Manifiesto base de Scoop (etiquetado en `REUSE.toml`) |

### Documentación y material visual original (`CC-BY-SA-4.0`)

Los siguientes archivos no-código creados exclusivamente para Taraseo se licencian bajo `CC-BY-SA-4.0`, en coincidencia exacta con `REUSE.toml` y `ADDITIONAL_TERMS.md`:

| Archivo en este proyecto | Licencia | Titular | Descripción |
|---|---|---|---|
| `README.md` | CC-BY-SA-4.0 | Haggi Tlahuisca | Documentación principal en español |
| `README_EN.md` | CC-BY-SA-4.0 | Haggi Tlahuisca | Documentación en inglés |
| `PROVENANCE.md` | CC-BY-SA-4.0 | Haggi Tlahuisca | Registro de procedencia del proyecto |
| `REUSE.toml` | CC-BY-SA-4.0 | Haggi Tlahuisca | Etiquetado SPDX de archivos binarios/visuales y JSON |
| `material visual Taraseo\paleta de colores.txt` | CC-BY-SA-4.0 | Haggi Tlahuisca | Especificación de la paleta visual de Taraseo |
| `material visual Taraseo\Taraseo-logo.png` | CC-BY-SA-4.0 | Haggi Tlahuisca | Logotipo maestro de Taraseo |
| `material visual Taraseo\Taraseo-logo-transparente.png` | CC-BY-SA-4.0 | Haggi Tlahuisca | Logotipo maestro de Taraseo con fondo transparente |
| `material visual Taraseo\Taraseo-nombre-transparente.png` | CC-BY-SA-4.0 | Haggi Tlahuisca | Logotipo tipográfico «TARASEO» con fondo transparente |
| `material visual Taraseo\logo-256.png` | CC-BY-SA-4.0 | Haggi Tlahuisca | Logo maestro 256×256 |
| `material visual Taraseo\logo-512.png` | CC-BY-SA-4.0 | Haggi Tlahuisca | Logo maestro 512×512 |
| `material visual Taraseo\app.ico` | CC-BY-SA-4.0 | Haggi Tlahuisca | Ícono maestro de aplicación |
| `packages\assets\logo-32.png` | CC-BY-SA-4.0 | Haggi Tlahuisca | Activo visual oficial de Taraseo (32×32) |
| `packages\assets\logo-128.png` | CC-BY-SA-4.0 | Haggi Tlahuisca | Activo visual oficial de Taraseo (128×128) |
| `packages\assets\logo-256.png` | CC-BY-SA-4.0 | Haggi Tlahuisca | Activo visual oficial de Taraseo (256×256) |
| `packages\assets\logo-512.png` | CC-BY-SA-4.0 | Haggi Tlahuisca | Activo visual oficial de Taraseo (512×512) |
| `src\shared\Resource\logo.png` | CC-BY-SA-4.0 | Haggi Tlahuisca | Logo integrado en `Taraseo.exe` |
| `src\shared\Resource\wordmark.png` | CC-BY-SA-4.0 | Haggi Tlahuisca | Logotipo tipográfico integrado en `Taraseo.exe` |
| `src\shared\Resource\main.ico` | CC-BY-SA-4.0 | Haggi Tlahuisca | Ícono ejecutable principal de `Taraseo.exe` |
| `src\settings\res\logo-256.png` | CC-BY-SA-4.0 | Haggi Tlahuisca | Logo integrado en `TaraseoApp.exe` |
| `src\settings\res\app.ico` | CC-BY-SA-4.0 | Haggi Tlahuisca | Ícono ejecutable de `TaraseoApp.exe` |
| `src\setup\wix\res\Taraseo_Banner.png` | CC-BY-SA-4.0 | Haggi Tlahuisca | Banner superior del asistente de instalación de Taraseo |
| `src\setup\wix\res\Taraseo_Dialog.png` | CC-BY-SA-4.0 | Haggi Tlahuisca | Panel lateral del asistente de instalación de Taraseo |
| `src\setup\wix\res\Taraseo_Ico_Up.ico` | CC-BY-SA-4.0 | Haggi Tlahuisca | Ícono propio de carpeta superior (paleta Taraseo) |
| `src\setup\wix\res\Taraseo_Ico_New.ico` | CC-BY-SA-4.0 | Haggi Tlahuisca | Ícono propio de nueva carpeta (paleta Taraseo) |
| `src\setup\wix\res\Taraseo_Ico_Warn.ico` | CC-BY-SA-4.0 | Haggi Tlahuisca | Ícono propio de advertencia (paleta Taraseo) |
| `src\setup\wix\res\Taraseo_Ico_Info.ico` | CC-BY-SA-4.0 | Haggi Tlahuisca | Ícono propio de información (paleta Taraseo) |
