# Taraseo

**Taraseo** es un administrador y extensor nativo del menú contextual del Explorador de archivos de Windows, ligero y escrito en **C++ nativo (Win32 API / COM / DirectComposition / Common Controls)**. Permite personalizar los elementos del menú contextual, crear comandos propios, organizar submenús y modificar o retirar entradas del sistema y de terceros, con **español (`es-MX.nss`) como idioma predeterminado**.

> English version available in [README_EN.md](README_EN.md).

---

## Características principales

- **100 % C++ nativo y ligero:** sin dependencias pesadas en tiempo de ejecución ni entornos externos de interfaz; respuesta inmediata en el menú contextual de Windows.
- **Renderizado vectorial moderno compatible con AGPL-3.0:** usa **ThorVG v1.1.4 (MIT)** enlazado de forma estática (CPU + SVG) para íconos vectoriales (`image.svg()`, `image.svgf()`, SVG en línea e `images.nss`) y **GDI+** (`GdiCanvas.h`) para primitivas de interfaz.
- **Español por defecto:** la interfaz, diálogos, mensajes de línea de comandos y menús predeterminados están traducidos al español (`src/bin/imports/lang/es-MX.nss`). Los demás idiomas se conservan en `src/bin/imports/lang/` como módulos opcionales.
- **Compatibilidad amplia con Windows:** compatible desde Windows 7 hasta Windows 11 (incluyendo la redirección del menú clásico en Windows 11 y compatibilidad con compilaciones Canary/Dev).
- **Configuración flexible por usuario o por equipo:** soporte para registro por equipo (`HKLM`) o por usuario sin permisos de administrador (`HKCU` mediante `-user`), y configuración editable en `%APPDATA%\Taraseo`.

---

## Guía de usuario e instalación

### Requisitos del sistema
- Windows 7, 8, 10 u 11 (64 bits; incluye soporte para aplicaciones de 32 bits mediante `taraseo.x86.dll`).

### Opciones de instalación

1. **Instalador MSI (recomendado):**
   - Descarga `Taraseo-1.0.0-x64.msi` desde la sección de [Releases](https://github.com/HaggiTlahuisca/taraseo/releases) y ejecútalo.
2. **Versión portable (ZIP):**
   - Descarga `Taraseo-1.0.0-x64-portable.zip`, descomprímelo en una carpeta permanente y registra Taraseo con:
     ```powershell
     .\taraseo.exe -register -user -treat -restart
     ```
3. **Gestores de paquetes (una vez publicados los manifiestos de la versión):**
   - **WinGet:** `winget install Taraseo.Taraseo` (manifiesto en `packages/winget/Taraseo.Taraseo.yaml`).
   - **Scoop:** mediante el manifiesto `packages/scoop/Taraseo.json`.
   - **Chocolatey:** mediante el paquete en `packages/choco/`.

### Comandos principales de `taraseo.exe`

```powershell
# Registrar para todo el equipo (requiere administrador) y activar menú clásico en Windows 11
taraseo.exe -register -treat -restart

# Registrar solo para el usuario actual (sin permisos de administrador)
taraseo.exe -register -user -treat -restart

# Anular el registro
taraseo.exe -unregister -restart
taraseo.exe -unregister -user -restart

# Inicializar o restablecer la configuración del usuario en %APPDATA%\Taraseo
taraseo.exe -config:init
taraseo.exe -config:reset

# Consultar la ruta de configuración activa o el estado general en JSON
taraseo.exe -config:path
taraseo.exe -status

# Mostrar la ayuda completa
taraseo.exe -?
```

### Cambio de idioma
Taraseo carga `src/bin/imports/lang/es-MX.nss` de forma predeterminada y detecta automáticamente el idioma del sistema si existe un archivo coincidente en `imports/lang/`. Para fijar un idioma manualmente, edita `taraseo.nss` y agrega o descomenta la línea `import lang 'imports/lang/<idioma>.nss'`.

---

## Guía para desarrolladores

### Requisitos previos para compilar
1. **Visual Studio 2022** (o *Build Tools for Visual Studio 2022*) con la carga de trabajo **Desarrollo para el escritorio con C++**:
   - Conjunto de herramientas **MSVC v143**.
   - **Windows 10/11 SDK**.
2. **WiX Toolset v4** (solo si vas a generar el instalador `.msi`):
   ```powershell
   dotnet tool install --global wix
   ```
3. **PowerShell** (incluido en Windows) para los guiones de empaquetado y cálculo de hashes SHA-256.
4. **CMake 3.25+** y **Rust estable (`x86_64-pc-windows-msvc`, 1.92+)** para compilar la interfaz gráfica `TaraseoApp.exe` (`src/settings`, basada en Slint 1.18.1 bajo licencia GPLv3).

### Clonado del repositorio
```powershell
git clone https://github.com/HaggiTlahuisca/taraseo.git
cd taraseo
```

### Compilación del núcleo
1. **Binarios principales (`taraseo.dll`, `taraseo.exe` y `ca.dll` en x64):**
   - Abre `src/Taraseo.sln` en Visual Studio 2022, elige **Release | x64** y compila la solución, o bien ejecuta desde *Developer PowerShell for VS 2022*:
     ```powershell
     msbuild src\Taraseo.sln /p:Configuration=Release /p:Platform=x64
     ```
2. **DLL de 32 bits (`taraseo.x86.dll`, para aplicaciones de 32 bits):**
   ```powershell
   .\scripts\build-x86-dll.ps1
   ```
3. **Aplicación de interfaz gráfica (`src/bin/TaraseoApp.exe`, x64 con Slint estático):**
   ```powershell
   cd src\settings
   cmake --preset x64-release
   cmake --build --preset x64-release
   ```
4. **Recompilación opcional de ThorVG (librerías estáticas):**
   - Las librerías estáticas precompiladas (`thorvg-x64.lib`, `thorvg-x86.lib` y `thorvg-arm64.lib`) ya están en `src/shared/Library/`. Si necesitas recompilarlas, abre o compila `src/3rdparty/thorvg/vc/thorvg.vcxproj` en `Release` para `x64`, `Win32` y `ARM64`.

### Empaquetado (instalador MSI y versión portable)
Una vez compilados los binarios en `src/bin/`:

1. **Generar el instalador MSI (`src/bin/Taraseo-1.0.0-x64.msi`):**
   ```powershell
   .\src\setup\build.cmd x64
   ```
2. **Generar el paquete portable (`src/bin/Taraseo-1.0.0-x64-portable.zip`):**
   ```powershell
   .\scripts\make-portable.ps1 -Version 1.0.0
   ```

### Cálculo de hashes SHA-256 y publicación de un release
1. **Calcular los hashes SHA-256 en PowerShell:**
   ```powershell
   Get-FileHash .\src\bin\Taraseo-1.0.0-x64.msi -Algorithm SHA256
   Get-FileHash .\src\bin\Taraseo-1.0.0-x64-portable.zip -Algorithm SHA256
   ```
2. **Actualizar los manifiestos de distribución** sustituyendo `PENDIENTE_AL_COMPILAR`:
   - Hash del `.msi` en `packages/winget/Taraseo.Taraseo.yaml` (`InstallerSha256`) y `packages/choco/tools/chocolateyinstall.ps1` (`checksum64`).
   - Hash del `.zip` en `packages/scoop/Taraseo.json` (`hash`).
3. **Publicar en GitHub Releases:**
   - Crea un release con la etiqueta `v1.0.0` en `https://github.com/HaggiTlahuisca/taraseo/releases` y adjunta `Taraseo-1.0.0-x64.msi` y `Taraseo-1.0.0-x64-portable.zip`.
   - *(Opcional)* En el futuro se puede añadir un flujo de trabajo de GitHub Actions que compile en `windows-latest`, genere ambos paquetes, calcule sus SHA-256 y los suba automáticamente al publicar una etiqueta `v*`.

---

## Estructura del proyecto

```text
Taraseo/
├── LICENSE                      # Licencia general del proyecto (AGPL-3.0-only)
├── PROVENANCE.md                # Registro de procedencia de archivos y terceros
├── README.md                    # Documentación general en español
├── README_EN.md                 # Documentación general en inglés
├── Licencias de terceros/       # Textos completos de licencias de terceros
├── material visual Taraseo/     # Activos visuales e íconos de Taraseo
├── packages/                    # Manifiestos de Chocolatey, Scoop y WinGet
├── scripts/                     # Guiones PowerShell de empaquetado y mantenimiento
├── templates/                   # Plantillas de colores, glifos y temas
└── src/
    ├── Taraseo.sln              # Solución principal de Visual Studio
    ├── 3rdparty/                # Bibliotecas de terceros (Detours y ThorVG v1.1.4)
    ├── bin/                     # Configuración predeterminada (taraseo.nss), imports/ y snippets/
    ├── dll/                     # Extensión del menú contextual (taraseo.dll)
    ├── exe/                     # Ejecutable de registro, lanzador y CLI (taraseo.exe)
    ├── settings/                # Interfaz gráfica de configuración en Slint/C++ (TaraseoApp.exe)
    ├── setup/                   # Instalador WiX (setup.wxs) y acción personalizada (ca)
    ├── shared/                  # Código compartido, recursos (Taraseo.rc, Taraseo.ttf) y librerías
    └── tools/                   # Utilidades auxiliares de fuente, hash y versionado
```

---

## Licencias y procedencia

- **Licencia del proyecto:** [AGPL-3.0-only](LICENSE).
- **Licencias de terceros:** los textos completos se encuentran en `Licencias de terceros/` (`LICENSE-Shell`, `LICENSE-Shell-pro`, `LICENSE-Detours`, `LICENSE-doctest`, `LICENSE-nlohmann`, `LICENSE-rubicbg`, `LICENSE-Slint` y `LICENSE-ThorVG`).
- **Trazabilidad:** el origen y estado de cada archivo derivado o incorporado de terceros está documentado en [PROVENANCE.md](PROVENANCE.md).
