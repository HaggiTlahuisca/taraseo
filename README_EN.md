# Taraseo

**Taraseo** is a lightweight, native context menu manager and extender for Windows File Explorer written in **100% native C++ (Win32 API / COM / DirectComposition / Common Controls)**. It lets you customize context menu entries, create custom commands, organize submenus, and modify or remove system and third-party items, with **Spanish (`es-MX.nss`) as the default language**.

> Versión en español disponible en [README.md](README.md).

---

## Key features

- **100% native and lightweight C++:** zero heavy runtime dependencies or external GUI frameworks; instant response in the Windows context menu.
- **AGPL-3.0-compatible vector rendering:** uses **ThorVG v1.1.4 (MIT)** statically linked (CPU + SVG) for SVG icons (`image.svg()`, `image.svgf()`, inline SVG, and `images.nss`) together with **GDI+** (`GdiCanvas.h`) for UI primitives.
- **Spanish by default:** the interface, dialogs, command-line messages, and default menus are translated into Spanish (`src/bin/imports/lang/es-MX.nss`). Additional languages are kept in `src/bin/imports/lang/` as optional modules.
- **Broad Windows compatibility:** supports Windows 7 through Windows 11 (including the Windows 11 classic context menu redirect and Canary/Dev build compatibility).
- **Flexible per-user or machine-wide configuration:** supports machine-wide registration (`HKLM`) or elevation-free per-user registration (`HKCU` via `-user`), with editable configuration in `%APPDATA%\Taraseo`.

---

## User guide and installation

### System requirements
- Windows 7, 8, 10, or 11 (64-bit; includes 32-bit application support via `taraseo.x86.dll`).

### Installation options

1. **MSI installer (recommended):**
   - Download `Taraseo-1.0.0-x64.msi` from the [Releases](https://github.com/HaggiTlahuisca/taraseo/releases) page and run it.
2. **Portable version (ZIP):**
   - Download `Taraseo-1.0.0-x64-portable.zip`, extract it to a permanent folder, and register Taraseo with:
     ```powershell
     .\taraseo.exe -register -user -treat -restart
     ```
3. **Package managers (once release manifests are published):**
   - **WinGet:** `winget install Taraseo.Taraseo` (manifest in `packages/winget/Taraseo.Taraseo.yaml`).
   - **Scoop:** via the manifest `packages/scoop/Taraseo.json`.
   - **Chocolatey:** via the package in `packages/choco/`.

### Common `taraseo.exe` commands

```powershell
# Register machine-wide (requires administrator) and enable the classic menu on Windows 11
taraseo.exe -register -treat -restart

# Register for the current user only (no administrator privileges required)
taraseo.exe -register -user -treat -restart

# Unregister
taraseo.exe -unregister -restart
taraseo.exe -unregister -user -restart

# Initialize or reset per-user configuration in %APPDATA%\Taraseo
taraseo.exe -config:init
taraseo.exe -config:reset

# Print active configuration path or full status as JSON
taraseo.exe -config:path
taraseo.exe -status

# Show complete help
taraseo.exe -?
```

### Changing the language
Taraseo loads `src/bin/imports/lang/es-MX.nss` by default and automatically matches the Windows display language when a corresponding file exists in `imports/lang/`. To force a specific language, edit `taraseo.nss` and add or uncomment `import lang 'imports/lang/<language>.nss'`.

---

## Developer guide

### Build prerequisites
1. **Visual Studio 2022** (or *Build Tools for Visual Studio 2022*) with the **Desktop development with C++** workload:
   - **MSVC v143** toolset.
   - **Windows 10/11 SDK**.
2. **WiX Toolset v4** (only required to build the `.msi` installer):
   ```powershell
   dotnet tool install --global wix
   ```
3. **PowerShell** (built into Windows) for packaging scripts and SHA-256 hash generation.
4. **CMake 3.25+** and **Rust stable (`x86_64-pc-windows-msvc`, 1.92+)** to build the `TaraseoApp.exe` settings GUI (`src/settings`, built with Slint 1.18.1 under GPLv3).

### Cloning the repository
```powershell
git clone https://github.com/HaggiTlahuisca/taraseo.git
cd taraseo
```

### Building the core
1. **Main binaries (`taraseo.dll`, `taraseo.exe`, and `ca.dll` for x64):**
   - Open `src/Taraseo.sln` in Visual Studio 2022, select **Release | x64**, and build the solution, or run from *Developer PowerShell for VS 2022*:
     ```powershell
     msbuild src\Taraseo.sln /p:Configuration=Release /p:Platform=x64
     ```
2. **32-bit DLL (`taraseo.x86.dll`, for 32-bit applications):**
   ```powershell
   .\scripts\build-x86-dll.ps1
   ```
3. **Settings GUI app (`src/bin/TaraseoApp.exe`, x64 with static Slint):**
   ```powershell
   cd src\settings
   cmake --preset x64-release
   cmake --build --preset x64-release
   ```
4. **Optional ThorVG rebuild (static libraries):**
   - Prebuilt static libraries (`thorvg-x64.lib`, `thorvg-x86.lib`, and `thorvg-arm64.lib`) are already located in `src/shared/Library/`. If you need to rebuild them, build `src/3rdparty/thorvg/vc/thorvg.vcxproj` in `Release` for `x64`, `Win32`, and `ARM64`.

### Packaging (MSI installer and portable ZIP)
Once the binaries are built in `src/bin/`:

1. **Build the MSI installer (`src/bin/Taraseo-1.0.0-x64.msi`):**
   ```powershell
   .\src\setup\build.cmd x64
   ```
2. **Build the portable ZIP (`src/bin/Taraseo-1.0.0-x64-portable.zip`):**
   ```powershell
   .\scripts\make-portable.ps1 -Version 1.0.0
   ```

### Generating SHA-256 hashes and publishing a release
1. **Compute SHA-256 hashes in PowerShell:**
   ```powershell
   Get-FileHash .\src\bin\Taraseo-1.0.0-x64.msi -Algorithm SHA256
   Get-FileHash .\src\bin\Taraseo-1.0.0-x64-portable.zip -Algorithm SHA256
   ```
2. **Update distribution manifests** by replacing `PENDIENTE_AL_COMPILAR`:
   - `.msi` hash in `packages/winget/Taraseo.Taraseo.yaml` (`InstallerSha256`) and `packages/choco/tools/chocolateyinstall.ps1` (`checksum64`).
   - `.zip` hash in `packages/scoop/Taraseo.json` (`hash`).
3. **Publish on GitHub Releases:**
   - Create a release tagged `v1.0.0` at `https://github.com/HaggiTlahuisca/taraseo/releases` and attach `Taraseo-1.0.0-x64.msi` and `Taraseo-1.0.0-x64-portable.zip`.
   - *(Optional)* A GitHub Actions workflow on `windows-latest` can later automate building both packages, computing SHA-256 hashes, and uploading release assets on every `v*` tag.

---

## Project structure

```text
Taraseo/
├── LICENSE                      # Project license (AGPL-3.0-only)
├── PROVENANCE.md                # Third-party and adapted file provenance log
├── README.md                    # Master documentation in Spanish
├── README_EN.md                 # Master documentation in English
├── Licencias de terceros/       # Full third-party license texts
├── material visual Taraseo/     # Taraseo visual assets and icons
├── packages/                    # Chocolatey, Scoop, and WinGet manifests
├── scripts/                     # Packaging and maintenance PowerShell scripts
├── templates/                   # Color, glyph, and theme templates
└── src/
    ├── Taraseo.sln              # Main Visual Studio solution
    ├── 3rdparty/                # Third-party libraries (Detours and ThorVG v1.1.4)
    ├── bin/                     # Default configuration (taraseo.nss), imports/, and snippets/
    ├── dll/                     # Context menu shell extension (taraseo.dll)
    ├── exe/                     # Registration, launcher, and CLI executable (taraseo.exe)
    ├── settings/                # Settings GUI app in Slint/C++ (TaraseoApp.exe)
    ├── setup/                   # WiX installer (setup.wxs) and custom action (ca)
    ├── shared/                  # Shared code, resources (Taraseo.rc, Taraseo.ttf), and libraries
    └── tools/                   # Auxiliary font, hash, and versioning tools
```

---

## Licensing and provenance

- **Project license:** [AGPL-3.0-only](LICENSE).
- **Third-party licenses:** full license texts are kept in `Licencias de terceros/` (`LICENSE-Shell`, `LICENSE-Shell-pro`, `LICENSE-Detours`, `LICENSE-doctest`, `LICENSE-nlohmann`, `LICENSE-rubicbg`, `LICENSE-Slint`, and `LICENSE-ThorVG`).
- **Provenance:** the origin and status of every third-party or adapted file are documented in [PROVENANCE.md](PROVENANCE.md).
