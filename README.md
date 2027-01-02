<!-- SPDX-FileCopyrightText: 2026 Haggi Tlahuisca -->
<!-- SPDX-License-Identifier: CC-BY-SA-4.0 -->

<p align="center">
  <img src="material%20visual%20Taraseo/Taraseo-logo-transparente.png" width="112" height="112" alt="Logotipo de Taraseo">
</p>

<h1 align="center">
  <img src="material%20visual%20Taraseo/Taraseo-nombre-transparente.png" width="380" alt="Taraseo">
</h1>

<p align="center">
  Administrador y extensor nativo del menú contextual del Explorador de archivos de Windows:<br>
  ligero, escrito en <b>C++ nativo (Win32 API / COM / DirectComposition / Common Controls)</b><br>
  y con <b>español (<code>es-MX.nss</code>)</b> como idioma predeterminado.
</p>

<p align="center">
  <a href="https://github.com/HaggiTlahuisca/taraseo/actions/workflows/build.yml"><img src="https://github.com/HaggiTlahuisca/taraseo/actions/workflows/build.yml/badge.svg?branch=main" alt="Compilación"></a>
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases/latest"><img src="https://img.shields.io/github/v/release/HaggiTlahuisca/taraseo?label=versi%C3%B3n&color=b5652a" alt="Última versión"></a>
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases"><img src="https://img.shields.io/github/downloads/HaggiTlahuisca/taraseo/total?label=descargas&color=2b9e96" alt="Descargas"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/licencia-AGPL--3.0--only-blue.svg" alt="Licencia: AGPL-3.0-only"></a>
</p>

<p align="center">
  <a href="#características-principales">Características</a> &middot;
  <a href="#guía-de-usuario-e-instalación"><b>Instalación</b></a> &middot;
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases"><b>Descargar</b></a> &middot;
  <a href="https://github.com/HaggiTlahuisca/taraseo/issues">Problemas</a> &middot;
  <a href="#guía-para-desarrolladores">Desarrolladores</a> &middot;
  <a href="#licencias-código-fuente-y-procedencia">Licencias</a> &middot;
  <a href="PROVENANCE.md">Procedencia</a> &middot;
  <a href="README_EN.md"><b>English</b></a>
</p>

<p align="center">
  <b>Descargar la última versión (v1.0.0):</b><br>
  Instaladores MSI:
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases/latest/download/Taraseo-1.0.0-x64.msi">x64</a> &middot;
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases/latest/download/Taraseo-1.0.0-arm64.msi">ARM64</a> &middot;
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases/latest/download/Taraseo-1.0.0-x86.msi">x86</a><br>
  Portables (ZIP):
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases/latest/download/Taraseo-1.0.0-x64-portable.zip">x64</a> &middot;
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases/latest/download/Taraseo-1.0.0-arm64-portable.zip">ARM64</a> &middot;
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases/latest/download/Taraseo-1.0.0-x86-portable.zip">x86</a> &middot;
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases">todas las versiones</a>
</p>

---

## Características principales

- **Núcleo 100 % C++ nativo y ligero:** respuesta inmediata en el menú contextual de Windows, enlazado con el CRT estático estándar de MSVC (`/MT`), sin dependencias externas en tiempo de ejecución ni necesidad de instalar el VC++ Redistributable.
- **Renderizado vectorial moderno compatible con AGPL-3.0-only:** usa **ThorVG v1.1.4 (MIT)** enlazado de forma estática (CPU + SVG) para íconos vectoriales (`image.svg()`, `image.svgf()`, SVG en línea e `images.nss`) y **GDI+** (`GdiCanvas.h`) para primitivas de interfaz.
- **Aplicación gráfica de configuración (`TaraseoApp.exe`):** interfaz moderna escrita en C++ y **Slint 1.18.1 (GNU GPL-3.0-only)** enlazada estáticamente con CRT estático (`/MT`), sin DLL externas.
- **Español por defecto:** la interfaz, diálogos, instalador MSI, mensajes de línea de comandos, fragmentos incluidos y menús predeterminados están en español (`imports\lang\es-MX.nss`). Los demás idiomas se conservan en `imports\lang\` como módulos opcionales.
- **Menú contextual completo en Windows 11 sin duplicados:** activa de forma predeterminada el menú contextual completo de Windows 11 (`-treat` habilitado por defecto; usa `-notreat` si prefieres desactivarlo) y oculta las entradas nativas repetidas de Windows para conservar las versiones unificadas de Taraseo (*Nuevo* en `new.nss`, *Portapapeles* en `clipboard.nss`, *Ir a* en `goto.nss` y barra de tareas en `taskbar.nss`).
- **Taraseo Herramientas de Administración (THA) y ajustes de privacidad/sistema:** además de la gestión de menús contextuales, Taraseo incluye un apartado dedicado dentro de `TaraseoApp` con ajustes opcionales de privacidad, telemetría, funciones de IA, rendimiento, red, servicios, interfaz y notificaciones (con punto de restauración automático en el primer cambio riesgoso y aviso emergente opcional en los siguientes). En el menú contextual (`imports\tha.nss`) se conservan únicamente los accesos rápidos esenciales: Terminal unificada, Modo Dios, Administrador de tareas, sesión/energía y accesos sin aviso de UAC.
- **Compatibilidad amplia con Windows:** compatible desde Windows 7 hasta Windows 11 (incluyendo compilaciones Canary/Dev).
- **Configuración flexible por usuario o por equipo:** soporte para registro por equipo (`HKLM`) o por usuario sin permisos de administrador (`HKCU` mediante `-user`), y configuración editable en `%APPDATA%\Taraseo`.
- **Personalización reversible de menús nativos y protección de terceros:** `imports\modify.nss` permite elegir entre el perfil predeterminado «Taraseo unificado» (`$taraseo_keep_native = 0`) o «Conservar entradas de Windows y terceros» (`$taraseo_keep_native = 1`), además de proteger elementos de terceros (como Quick Share) y aceptar excepciones con `$taraseo_never_hide`.
- **Accesos sin aviso de UAC y reparación automática:** THA crea tareas `SinUAC_*` con lanzador propio (`Taraseo.exe -run-uac <tarea>`, sin ventana ni `.vbs`), actualiza todos los `.lnk` del programa (Inicio, escritorio, barra de tareas, inicio rápido y Enviar a) y permite repararlos o migrarlos desde **THA → Reaplicar accesos sin UAC**.
- **Mapeo de programas en varios discos con consentimiento:** en **Abrir con**, si existen varios discos fijos, TaraseoApp solicita permiso explícito para explorar las carpetas de programas en las unidades seleccionadas (con tiempo límite por unidad para no bloquear discos en reposo).
- **Navegación con historial en TaraseoApp:** botones **Atrás** y **Adelante** en todas las páginas, atajos `Alt+Izquierda` / `Alt+Derecha`, botones laterales del ratón y confirmación ante cambios sin guardar.

---

## Guía de usuario e instalación

### Requisitos del sistema
- Windows 7, 8, 10 u 11 en arquitectura **x64** (recomendada para la mayoría de equipos; incluye soporte para aplicaciones de 32 bits mediante `taraseo.x86.dll`), **x86** (32 bits) o **ARM64**.

### Opciones de instalación

1. **Instalador MSI (recomendado):**
   - Descarga el instalador correspondiente a tu equipo (`Taraseo-1.0.0-x64.msi`, `Taraseo-1.0.0-arm64.msi` o `Taraseo-1.0.0-x86.msi`) desde la sección **Releases** del repositorio y ejecútalo.
2. **Versión portable (ZIP):**
   - Descarga el paquete portable de tu arquitectura (`Taraseo-1.0.0-x64-portable.zip`, `Taraseo-1.0.0-arm64-portable.zip` o `Taraseo-1.0.0-x86-portable.zip`), descomprímelo en una carpeta permanente (por ejemplo `%LOCALAPPDATA%\Programs\Taraseo`) y registra Taraseo desde esa carpeta en PowerShell o Símbolo del sistema:
     ```powershell
     .\Taraseo.exe -register -user -restart
     ```
3. **Gestores de paquetes (si se publican manifiestos para el repositorio):**
   - **WinGet:** manifiesto base en `packages/winget/Taraseo.Taraseo.yaml`.
   - **Scoop:** manifiesto base en `packages/scoop/Taraseo.json`.
   - **Chocolatey:** paquete base en `packages/choco/`.

### Comandos principales de `Taraseo.exe`

*(Si el instalador no agrega la carpeta de Taraseo al `PATH` del sistema, sitúate en la carpeta de instalación y antepón `.\` a cada comando, por ejemplo `.\Taraseo.exe -status`).*

```powershell
# Registrar para todo el equipo (requiere administrador; activa el menú completo en Windows 11 por defecto)
Taraseo.exe -register -restart

# Registrar solo para el usuario actual (sin permisos de administrador)
Taraseo.exe -register -user -restart

# Registrar sin activar el menú clásico completo en Windows 11 (opcional)
Taraseo.exe -register -user -notreat -restart

# Anular el registro
Taraseo.exe -unregister -restart
Taraseo.exe -unregister -user -restart

# Inicializar o restablecer la configuración del usuario en %APPDATA%\Taraseo
Taraseo.exe -config:init
Taraseo.exe -config:reset

# Consultar la ruta de configuración activa o el estado general en JSON
Taraseo.exe -config:path
Taraseo.exe -status

# Mostrar la ayuda completa
Taraseo.exe -?
```

### Cambio de idioma
Taraseo incluye `imports\lang\es-MX.nss` como idioma base predeterminado (siempre cargado primero como respaldo) y busca automáticamente el archivo coincidente con el idioma del sistema en `imports\lang\`. Para fijar un idioma manualmente, edita `taraseo.nss` en tu carpeta de configuración y agrega o descomenta la línea `import lang 'imports/lang/<idioma>.nss'`.

### Registro y cómo reportar un problema
Taraseo escribe un registro local, `taraseo.log`, junto a sus archivos. Si esa carpeta no permite escribir (por ejemplo, en `Archivos de programa`), lo escribe en `%LOCALAPPDATA%\Taraseo`. Para verlo, abre TaraseoApp, ve a la página **Inicio** y revisa la sección **Diagnósticos**; el enlace **Solo incidentes** muestra únicamente los sucesos que conviene reportar, como un cierre inesperado, un cierre anormal de la sesión anterior o un fallo al guardar la configuración.

Para reportar un problema:
1. Abre **Diagnósticos** en la página Inicio.
2. Pulsa **Copiar resumen para reportar**. El resumen incluye la versión, la ruta del registro y las entradas recientes. Tu carpeta de usuario aparece como `%USERPROFILE%` y tu nombre de usuario como «usuario».
3. Revisa el texto antes de compartirlo y pégalo en tu reporte.

Detalles de funcionamiento:
- El registro es **local**. Taraseo no envía datos a ningún servidor ni incluye telemetría.
- Cuando `taraseo.log` llega a 1 MB, su contenido anterior pasa a `taraseo.log.1` y el registro empieza de nuevo.
- Mientras TaraseoApp está abierta existe `%APPDATA%\Taraseo\sesion-en-curso.txt`, que se borra al cerrarla. Si al iniciar sigue ahí, el registro indica un «cierre anormal anterior». No borres ese archivo mientras la app está abierta.
- Algunos cierres de Windows no pasan por el registro de excepciones de TaraseoApp (por ejemplo, el fallo rápido `0xc0000409`). Esos cierres aparecen solo como cierre anormal en el siguiente inicio.

---

## Guía para desarrolladores

### Programas necesarios (obligatorios)

Cada programa debe instalarse en Windows de 64 bits (agregándolo al `PATH` del sistema cuando el instalador ofrezca la opción):

- **Visual Studio 2022** (Community, Professional o Enterprise) *o bien* **Build Tools para Visual Studio 2022** — elegir una sola opción e instalar la carga de trabajo **Desarrollo para el escritorio con C++** con estos componentes:
  - **MSVC v143** (herramientas de compilación de C++ x64/x86 para VS 2022).
  - **Windows 10 SDK** o **Windows 11 SDK** (versión `10.0.*`).
  - **MSBuild** (incluido con la carga de trabajo de C++).
- **CMake 3.25 o superior** — necesario para configurar y compilar `TaraseoApp.exe` (`src/settings`).
- **Rust estable 1.92 o superior** (instalado con `rustup`, objetivo predeterminado `x86_64-pc-windows-msvc`, con `rustc` y `cargo` en el `PATH`) — necesario para compilar **Slint 1.18.1 (GPL-3.0-only)** como biblioteca estática integrada en `TaraseoApp.exe`.
- **Git para Windows** — necesario para clonar el repositorio y para que CMake (`FetchContent`) descargue el código fuente de Slint `v1.18.1` y Corrosion en la primera compilación.
- **Windows PowerShell 5.1** (incluido en Windows) — necesario para ejecutar los scripts de compilación auxiliar (`scripts/build-x86-dll.ps1`), empaquetado portable (`scripts/make-portable.ps1`) y cálculo de hashes SHA-256.

> **Nota:** La primera compilación de `TaraseoApp.exe` requiere conexión a internet para que CMake y Cargo descarguen Slint `v1.18.1`, Corrosion y las dependencias de Rust.

---

### Clonado del repositorio

Abre PowerShell en la carpeta donde quieras guardar el código fuente y clona el repositorio:

```powershell
git clone [https://github.com/HaggiTlahuisca/taraseo.git](https://github.com/HaggiTlahuisca/taraseo.git)
cd taraseo
```

En todos los pasos siguientes se llamará **raíz del repositorio** a esta carpeta `taraseo` (la que contiene `README.md`, `LICENSE`, `ADDITIONAL_TERMS.md`, `scripts/` y `src/`).

---

### Opción rápida: compilar todo en un solo paso (`scripts\compilar-todo.ps1`)

Si prefieres no ejecutar cada paso manualmente ni cambiar de carpeta, puedes usar el script unificado desde la **raíz del repositorio** (carga automáticamente el entorno de Visual Studio 2022 si no lo ejecutas desde Developer PowerShell):

```powershell
# Compila todo para x64: TaraseoApp.exe, taraseo.x86.dll, núcleo, MSI, ZIP portable y SHA256SUMS.txt
.\scripts\compilar-todo.ps1

# Compilar las tres arquitecturas (x64, x86 y ARM64)
.\scripts\compilar-todo.ps1 -Arch all

# Recompilar solo el núcleo y los paquetes sin volver a compilar TaraseoApp.exe
.\scripts\compilar-todo.ps1 -SkipApp
```

Todos los ejecutables (`Taraseo.exe`, `TaraseoApp.exe`), instaladores MSI, paquetes portables ZIP y `SHA256SUMS.txt` se guardan directamente en `packages\` sin duplicarse en `src\bin\`.

Si deseas compilar cada componente por separado, conserva y sigue los pasos manuales de abajo.

---

### Paso 1: Compilar el núcleo (`Taraseo.dll`, `taraseo.x86.dll`, `Taraseo.exe` y `ca.dll`)

Elige el método correspondiente según hayas instalado **Visual Studio 2022** o **Build Tools para Visual Studio 2022**.

#### Opción A: Usando Visual Studio 2022 (entorno gráfico IDE)

1. Abre **Visual Studio 2022**.
2. Selecciona **Abrir un proyecto o una solución** y abre el archivo `src\Taraseo.sln` ubicado dentro de la raíz del repositorio.
3. En la barra superior de Visual Studio, elige la configuración **release** y la plataforma **x64**.
4. En el menú superior, haz clic en **Compilar > Compilar solución** (o pulsa `Ctrl + Shift + B`).
   - Esto genera `Taraseo.dll`, `Taraseo.exe` y `ca.dll` dentro de `src\bin\` (y copia automáticamente `Taraseo.exe` a `packages\`).
   - *(Si el proyecto `setup` marca advertencia porque aún no existen `taraseo.x86.dll` o `TaraseoApp.exe`, es normal: compila los proyectos `dll`, `exe` y `ca` primero y vuelve a generar el instalador al final).*
5. Para generar la biblioteca de 32 bits (`src\bin\taraseo.x86.dll`, necesaria para programas de 32 bits en Windows de 64 bits), abre **Developer PowerShell for VS 2022** desde el menú Inicio de Windows, sitúate en la **raíz del repositorio** y ejecuta:
   ```powershell
   cd C:\ruta\a\taraseo
   .\scripts\build-x86-dll.ps1
   ```

#### Opción B: Usando Build Tools para Visual Studio 2022 (línea de comandos)

1. Abre el menú Inicio de Windows y busca **Developer PowerShell for VS 2022** (o **Developer Command Prompt for VS 2022**).
   - Es importante usar esa terminal (y no una ventana normal de PowerShell) porque carga automáticamente `msbuild`, el compilador `cl.exe` y las rutas del Windows SDK en el `PATH`.
2. Sitúate en la **raíz del repositorio** (la carpeta que contiene `src\` y `scripts\`):
   ```powershell
   cd C:\ruta\a\taraseo
   ```
3. Compila primero la biblioteca de 32 bits (`src\bin\taraseo.x86.dll`):
   ```powershell
   .\scripts\build-x86-dll.ps1
   ```
4. Compila los binarios principales de 64 bits (`Taraseo.dll`, `Taraseo.exe` y `ca.dll` en `src\bin\`; `Taraseo.exe` también se copia automáticamente a `packages\`):
   ```powershell
   msbuild src\Taraseo.sln "-t:dll;exe;ca" -m -p:Configuration=release -p:Platform=x64
   ```

---

### Paso 2: Compilar la interfaz gráfica (`src\bin\TaraseoApp.exe`)

1. Abre **Developer PowerShell for VS 2022** (o una terminal PowerShell normal si `cmake`, `git`, `rustc` y `cargo` ya están en el `PATH`).
2. Sitúate dentro de la subcarpeta `src\settings` a partir de la raíz del repositorio:
   ```powershell
   cd C:\ruta\a\taraseo\src\settings
   ```
3. Configura el proyecto con el preajuste de lanzamiento (compila Slint 1.18.1 estáticamente sin DLL externas):
   ```powershell
   cmake --preset x64-release
   ```
   - *(Opcional)* Para apuntar el comprobador de actualizaciones a un fork propio en GitHub, agrega `-DTARASEO_GITHUB_REPO=<usuario>/taraseo` al comando anterior (el valor predeterminado es `HaggiTlahuisca/taraseo`).
4. Compila `TaraseoApp.exe` (la primera vez puede tardar varios minutos mientras Cargo compila Slint y sus dependencias):
   ```powershell
   cmake --build --preset x64-release
   ```
5. Al terminar, el ejecutable aparecerá en `src\bin\TaraseoApp.exe` y se copiará automáticamente a `packages\TaraseoApp.exe`.

---

### Paso 3: Empaquetar la versión portable (`.zip`)

Una vez que `Taraseo.dll`, `taraseo.x86.dll`, `Taraseo.exe` y `TaraseoApp.exe` estén compilados en `src\bin\`:

1. Sitúate en la **raíz del repositorio** en PowerShell:
   ```powershell
   cd C:\ruta\a\taraseo
   ```
2. Ejecuta el script de empaquetado portable (puedes indicar `-Arch x64`, `-Arch x86` o `-Arch arm64`; el valor predeterminado es `x64`):
   ```powershell
   .\scripts\make-portable.ps1 -Version 1.0.0 -Arch x64
   ```
   - Esto genera `packages\Taraseo-1.0.0-<arquitectura>-portable.zip` incluyendo `LICENSE`, `ADDITIONAL_TERMS.md`, `PROVENANCE.md`, `README.md`, `README_EN.md`, `REUSE.toml` y la carpeta `Licencias de terceros/`. *(En `x86` no se incluye `TaraseoApp.exe`, pues la app gráfica se compila solo para `x64` y corre por emulación en `ARM64`).*

---

### Paso 4: Empaquetar el instalador `.msi` (si instalaste WiX Toolset)

Con todos los binarios ya generados en `src\bin\`, desde la **raíz del repositorio** puedes generar `packages\Taraseo-1.0.0-x64.msi` de cualquiera de estas dos maneras:

- **Con el script de WiX CLI (`wix.exe` en el `PATH`):**
  ```powershell
  cd C:\ruta\a\taraseo
  .\src\setup\build.cmd x64
  ```
- **Con MSBuild (requiere `.NET SDK` instalado) desde *Developer PowerShell for VS 2022*:**
  ```powershell
  cd C:\ruta\a\taraseo
  msbuild src\Taraseo.sln -t:setup -p:Configuration=release -p:Platform=x64 -p:RequireAppExe=true
  ```

---

### Paso 5: Calcular hashes SHA-256 y publicar un lanzamiento (release)

1. Desde la **raíz del repositorio** en PowerShell, calcula los hashes SHA-256 de los paquetes generados en `packages\`:
   ```powershell
   Get-FileHash .\packages\Taraseo-1.0.0-x64.msi -Algorithm SHA256
   Get-FileHash .\packages\Taraseo-1.0.0-x64-portable.zip -Algorithm SHA256
   ```
2. Si vas a distribuir manifiestos de gestores de paquetes, actualiza los hashes SHA-256 correspondientes en:
   - `packages/winget/Taraseo.Taraseo.yaml` (`InstallerUrl` e `InstallerSha256`)
   - `packages/choco/taraseo.nuspec` y `packages/choco/tools/chocolateyinstall.ps1` (`$url64` y `checksum64`)
   - `packages/scoop/Taraseo.json` (`url` y `hash`)
3. Para publicar el lanzamiento en GitHub:
   - Crea un nuevo **Release** con la etiqueta `v1.0.0` en la sección **Releases** de `https://github.com/HaggiTlahuisca/taraseo` y adjunta `Taraseo-1.0.0-x64.msi` y `Taraseo-1.0.0-x64-portable.zip`.
4. **Compilación automática con GitHub Actions:**
   - El repositorio incluye el flujo de trabajo `.github/workflows/build.yml`, que compila automáticamente `TaraseoApp.exe`, el núcleo (en `x64`, `x86` y `ARM64`), los instaladores `.msi` y los paquetes portables `.zip` (`x64`, `x86` y `ARM64`) como artefactos descargables en cada `push` a `main`, `pull_request` o ejecución manual (`workflow_dispatch`).

---

### Opcionales

Los siguientes programas y componentes **no son necesarios** para compilar y usar Taraseo en `x64`; instálalos únicamente si necesitas la función indicada en cada caso:

- **WiX Toolset v5 o superior** (por ejemplo v5.0.2 o v7.x) — utilizado exclusivamente como herramienta externa de empaquetado para generar el instalador `.msi` (`Taraseo-1.0.0-x64.msi`). Puede instalarse de forma nativa o como herramienta global de .NET (`dotnet tool install --global wix`).
- **.NET SDK 8.0 o superior** (recomendado **.NET 9.0 SDK**) — necesario únicamente si instalas WiX Toolset mediante `dotnet tool`, si compilas el proyecto `src/setup/wix/setup.wixproj` directamente desde MSBuild/Visual Studio, o si deseas compilar la utilidad auxiliar `src/tools/hash/hash.csproj`.
- **Componente ARM64 de Visual Studio 2022 (`MSVC v143 - C++ ARM64/ARM64EC build tools`)** — necesario únicamente si deseas compilar binarios de Taraseo o bibliotecas de ThorVG para Windows en arquitectura `ARM64`.
- **PowerShell 7 (`pwsh`)** — alternativa moderna a Windows PowerShell 5.1; útil si ejecutas todos los scripts de verificación y mantenimiento en `scripts/` con el mismo entorno usado en integración continua (CI).
- **`slint-tr-extractor` 1.18.1** (`cargo install slint-tr-extractor --version 1.18.1`) — necesario únicamente si modificas textos traducibles en los archivos `.slint` de la interfaz gráfica (`src/settings/ui/`) y necesitas regenerar las plantillas `.pot`/`.po` con `scripts/update-translations.ps1`.
- **Recompilación de ThorVG (`src/3rdparty/thorvg/vc/thorvg.vcxproj`)** — las bibliotecas estáticas precompiladas (`thorvg-x64.lib`, `thorvg-x86.lib` y `thorvg-arm64.lib`) ya están incluidas en `src/shared/Library/`. Solo es necesario recompilar este proyecto en `Release` (`x64`, `Win32`, `ARM64`) si se actualiza o modifica el código fuente de ThorVG.

---

## Estructura del proyecto

```text
Taraseo/
├── ADDITIONAL_TERMS.md          # Aviso de copyright, términos adicionales (§7) y alcance CC BY-SA
├── LICENSE                      # Texto oficial literal de AGPL-3.0 (FSF)
├── PROVENANCE.md                # Registro de procedencia de archivos y licencias
├── README.md                    # Documentación general en español (CC-BY-SA-4.0)
├── README_EN.md                 # Documentación general en inglés (CC-BY-SA-4.0)
├── REUSE.toml                   # Etiquetado SPDX de archivos visuales y JSON
├── .github/workflows/           # Flujos de trabajo de GitHub Actions (build.yml)
├── Licencias de terceros/       # Textos completos de licencias de terceros (10 archivos)
├── material visual Taraseo/     # Activos visuales, íconos y paleta de Taraseo
├── packages/                    # Manifiestos base de Chocolatey, Scoop y WinGet
├── scripts/                     # Scripts PowerShell de compilación, empaquetado y verificación
├── templates/                   # Plantillas de colores, glifos y temas
└── src/
    ├── Taraseo.sln              # Solución principal de Visual Studio 2022
    ├── 3rdparty/                # Bibliotecas de terceros (Detours y ThorVG v1.1.4)
    ├── bin/                     # Configuración predeterminada (taraseo.nss), imports/ y snippets/
    ├── dll/                     # Extensión del menú contextual (Taraseo.dll)
    ├── exe/                     # Ejecutable de registro, lanzador y CLI (Taraseo.exe)
    ├── settings/                # Interfaz gráfica de configuración en Slint/C++ (TaraseoApp.exe)
    ├── setup/                   # Instalador WiX propio en español (setup.wxs, ui.wxi) y acción personalizada (ca)
    ├── shared/                  # Código compartido, recursos (Taraseo.rc, Taraseo.ttf) y bibliotecas
    └── tools/                   # Utilidades auxiliares de fuente, hash y versionado
```

---

## Licencias, código fuente y procedencia

- **Código fuente original de Taraseo:** [AGPL-3.0-only](LICENSE), complementada por los términos adicionales de la Sección 7 detallados en [ADDITIONAL_TERMS.md](ADDITIONAL_TERMS.md).
- **Documentación y material visual original:** [CC-BY-SA-4.0](https://creativecommons.org/licenses/by-sa/4.0/legalcode), según la relación exacta de archivos en [ADDITIONAL_TERMS.md](ADDITIONAL_TERMS.md) y `REUSE.toml`.
- **Código fuente correspondiente (Sección 6 de AGPL-3.0):** el código fuente correspondiente de cada versión publicada (etiqueta `v1.0.0` y posteriores) se encuentra disponible de forma gratuita en el mismo repositorio de GitHub (`https://github.com/HaggiTlahuisca/taraseo`) junto con los scripts de compilación y empaquetado.
- **Bibliotecas de sistema y herramientas externas:** las bibliotecas estándar de Windows y el CRT estático de MSVC (`/MT`) quedan cubiertos por la excepción de bibliotecas de sistema de la Sección 1 de AGPL-3.0; WiX Toolset se emplea únicamente como herramienta externa en tiempo de compilación.
- **Licencias de terceros:** los textos completos se encuentran en `Licencias de terceros/` (`LICENSE-Detours`, `LICENSE-doctest`, `LICENSE-fluentui-system-icons`, `LICENSE-nlohmann`, `LICENSE-rubicbg`, `LICENSE-Shell`, `LICENSE-Shell-pro`, `LICENSE-Slint`, `LICENSE-stb` y `LICENSE-ThorVG`).
- **Trazabilidad:** el origen y la licencia de cada archivo derivado o incorporado de terceros están documentados en [PROVENANCE.md](PROVENANCE.md).