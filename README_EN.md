<!-- SPDX-FileCopyrightText: 2026 Haggi Tlahuisca -->
<!-- SPDX-License-Identifier: CC-BY-SA-4.0 -->

<p align="center">
  <img src="material%20visual%20Taraseo/Taraseo-logo-transparente.png" width="112" height="112" alt="Taraseo logo">
</p>

<h1 align="center">
  <img src="material%20visual%20Taraseo/Taraseo-nombre-transparente.png" width="380" alt="Taraseo">
</h1>

<p align="center">
  Native context menu manager and extender for Windows File Explorer:<br>
  lightweight, written in <b>native C++ (Win32 API / COM / DirectComposition / Common Controls)</b>,<br>
  with <b>Spanish (<code>es-MX.nss</code>)</b> as the default language.
</p>

<p align="center">
  <a href="https://github.com/HaggiTlahuisca/taraseo/actions/workflows/build.yml"><img src="https://github.com/HaggiTlahuisca/taraseo/actions/workflows/build.yml/badge.svg?branch=main" alt="Build"></a>
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases/latest"><img src="https://img.shields.io/github/v/release/HaggiTlahuisca/taraseo?label=release&color=b5652a" alt="Latest release"></a>
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases"><img src="https://img.shields.io/github/downloads/HaggiTlahuisca/taraseo/total?label=downloads&color=2b9e96" alt="Downloads"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-AGPL--3.0--only-blue.svg" alt="License: AGPL-3.0-only"></a>
</p>

<p align="center">
  <a href="#key-features">Features</a> &middot;
  <a href="#user-and-installation-guide"><b>Install</b></a> &middot;
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases"><b>Download</b></a> &middot;
  <a href="https://github.com/HaggiTlahuisca/taraseo/issues">Issues</a> &middot;
  <a href="#developer-guide">Developers</a> &middot;
  <a href="#licensing-source-code-and-provenance">Licensing</a> &middot;
  <a href="PROVENANCE.md">Provenance</a> &middot;
  <a href="README.md"><b>Español</b></a>
</p>

<p align="center">
  <b>Download the latest release (v1.0.0):</b><br>
  MSI installers:
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases/latest/download/Taraseo-1.0.0-x64.msi">x64</a> &middot;
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases/latest/download/Taraseo-1.0.0-arm64.msi">ARM64</a> &middot;
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases/latest/download/Taraseo-1.0.0-x86.msi">x86</a><br>
  Portable (ZIP):
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases/latest/download/Taraseo-1.0.0-x64-portable.zip">x64</a> &middot;
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases/latest/download/Taraseo-1.0.0-arm64-portable.zip">ARM64</a> &middot;
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases/latest/download/Taraseo-1.0.0-x86-portable.zip">x86</a> &middot;
  <a href="https://github.com/HaggiTlahuisca/taraseo/releases">all releases</a>
</p>

> Versión en español disponible en [README.md](README.md).

---

## Key features

- **Lightweight native C++ core:** instant response in the Windows context menu, linked against the standard static MSVC CRT (`/MT`), with no external runtime dependencies and no VC++ Redistributable required.
- **Modern vector rendering compatible with AGPL-3.0-only:** uses statically linked **ThorVG v1.1.4 (MIT)** (CPU + SVG) for vector icons (`image.svg()`, `image.svgf()`, inline SVG, and `images.nss`), and **GDI+** (`GdiCanvas.h`) for UI primitives.
- **Graphical settings app (`TaraseoApp.exe`):** modern interface built with C++ and **Slint 1.18.1 (GNU GPL-3.0-only)** statically linked with the static CRT (`/MT`) and no external DLLs.
- **Spanish by default:** UI, dialogs, MSI installer, CLI messages, included snippets, and default menus are in Spanish (`imports\lang\es-MX.nss`). Other languages remain in `imports\lang\` as optional modules.
- **Full Windows 11 context menu without duplicates:** enables the full Windows 11 context menu by default (`-treat` enabled by default; pass `-notreat` to opt out) and hides duplicate native Windows entries to keep Taraseo's unified replacements (*New* in `new.nss`, *Clipboard* in `clipboard.nss`, *Go to* in `goto.nss`, and taskbar entries in `taskbar.nss`).
- **Taraseo Administration Tools (THA) & privacy/system tweaks:** in addition to context menu management, `TaraseoApp` includes a dedicated section with optional privacy, telemetry, AI, performance, network, services, interface, and notification tweaks (automatically creating a system restore point on the first risky change and prompting on subsequent ones). The right-click menu (`imports\tha.nss`) stays clean with only quick essentials: unified Terminal, God Mode, Task Manager, session/power controls, and UAC bypass shortcuts.
- **Broad Windows compatibility:** works from Windows 7 through Windows 11 (including Canary/Dev builds).
- **Flexible per-user or per-machine setup:** supports machine-wide registration (`HKLM`) or non-admin per-user registration (`HKCU` via `-user`), with editable configuration in `%APPDATA%\Taraseo`.
- **Reversible native-menu customization and third-party protection:** `imports\modify.nss` supports switching between the default unified profile (`$taraseo_keep_native = 0`) and keeping Windows/third-party entries (`$taraseo_keep_native = 1`), protects third-party handlers (such as Quick Share), and supports custom exceptions via `$taraseo_never_hide`.
- **UAC-free shortcuts and automatic repair:** THA creates `SinUAC_*` scheduled tasks using Taraseo's own windowless launcher (`Taraseo.exe -run-uac <task>`), updates all `.lnk` shortcuts for the program (Start Menu, desktop, taskbar, Quick Launch, and Send To), and can repair/migrate them from **THA → Reapply UAC-free shortcuts**.
- **Multi-drive app discovery with explicit consent:** on the **Open with** page, when multiple fixed drives are present, TaraseoApp asks for explicit permission to scan standard program folders on selected drives (with per-drive timeouts so sleeping HDDs never freeze the UI).
- **Session navigation history in TaraseoApp:** **Back** and **Forward** buttons across all pages, `Alt+Left` / `Alt+Right` shortcuts, mouse side buttons, and unsaved-changes confirmation.

---

## User and installation guide

### System requirements
- Windows 7, 8, 10, or 11 on **x64** (recommended for most PCs; includes 32-bit application support via `taraseo.x86.dll`), **x86** (32-bit), or **ARM64**.

### Installation options

1. **MSI installer (recommended):**
   - Download the installer for your architecture (`Taraseo-1.0.0-x64.msi`, `Taraseo-1.0.0-arm64.msi`, or `Taraseo-1.0.0-x86.msi`) from the repository **Releases** page and run it.
2. **Portable edition (ZIP):**
   - Download the portable package for your architecture (`Taraseo-1.0.0-x64-portable.zip`, `Taraseo-1.0.0-arm64-portable.zip`, or `Taraseo-1.0.0-x86-portable.zip`), extract it to a permanent folder (for example `%LOCALAPPDATA%\Programs\Taraseo`), and register Taraseo from that folder in PowerShell or Command Prompt:
     ```powershell
     .\Taraseo.exe -register -user -restart
     ```
3. **Package managers (if manifests are published for the repository):**
   - **WinGet:** base manifest in `packages/winget/Taraseo.Taraseo.yaml`.
   - **Scoop:** base manifest in `packages/scoop/Taraseo.json`.
   - **Chocolatey:** base package in `packages/choco/`.

### Main `Taraseo.exe` commands

*(If the installer does not add Taraseo's folder to your system `PATH`, run commands from the installation folder with a leading `.\`, for example `.\Taraseo.exe -status`.)*

```powershell
# Register system-wide (requires administrator; enables the full Windows 11 menu by default)
Taraseo.exe -register -restart

# Register for the current user only (no administrator rights required)
Taraseo.exe -register -user -restart

# Register without enabling the full classic Windows 11 menu (optional)
Taraseo.exe -register -user -notreat -restart

# Unregister
Taraseo.exe -unregister -restart
Taraseo.exe -unregister -user -restart

# Initialize or reset user configuration in %APPDATA%\Taraseo
Taraseo.exe -config:init
Taraseo.exe -config:reset

# Show the active configuration path or overall status as JSON
Taraseo.exe -config:path
Taraseo.exe -status

# Display full help
Taraseo.exe -?
```

### Changing the language
Taraseo ships with `imports\lang\es-MX.nss` as its base default language (always loaded first as fallback) and automatically checks `imports\lang\` for a file matching the system locale. To pin a language manually, edit `taraseo.nss` in your configuration folder and add or uncomment `import lang 'imports/lang/<locale>.nss'`.

### Log and how to report a problem
Taraseo writes a local log, `taraseo.log`, next to its files. If that folder is not writable (for example, in `Program Files`), it writes to `%LOCALAPPDATA%\Taraseo` instead. To view it, open TaraseoApp, go to the **Home** page and check the **Diagnostics** section; the **Incidents only** link shows only the events worth reporting, such as an unexpected crash, an abnormal end of the previous session, or a failure to save the configuration.

To report a problem:
1. Open **Diagnostics** on the Home page.
2. Click **Copy summary for reporting**. The summary includes the version, the log path, and the recent entries. Your user profile folder appears as `%USERPROFILE%` and your user name as "usuario".
3. Review the text before sharing it, then paste it into your report.

Details:
- The log is **local**. Taraseo does not send data to any server and includes no telemetry.
- When `taraseo.log` reaches 1 MB, its previous contents move to `taraseo.log.1` and the log starts again.
- While TaraseoApp is open, `%APPDATA%\Taraseo\sesion-en-curso.txt` exists and is deleted when the app closes. If it is still there at startup, the log reports an "abnormal end of the previous session". Do not delete that file while the app is open.
- Some Windows-level crashes do not go through TaraseoApp's exception handler (for example, the fast-fail exception `0xc0000409`). Those appear only as an abnormal end at the next startup.

---

## Developer guide

### Prerequisites (required)

Install each tool on 64-bit Windows (adding it to the system `PATH` when the installer offers the option):

- **Visual Studio 2022** (Community, Professional, or Enterprise) *or* **Build Tools for Visual Studio 2022** — pick one option and install the **Desktop development with C++** workload with:
  - **MSVC v143** (x64/x86 C++ build tools for VS 2022).
  - **Windows 10 SDK** or **Windows 11 SDK** (version `10.0.*`).
  - **MSBuild** (included with the C++ workload).
- **CMake 3.25 or newer** — required to configure and build `TaraseoApp.exe` (`src/settings`).
- **Stable Rust 1.92 or newer** (installed via `rustup`, default target `x86_64-pc-windows-msvc`, with `rustc` and `cargo` on `PATH`) — required to compile **Slint 1.18.1 (GPL-3.0-only)** as a static library embedded in `TaraseoApp.exe`.
- **Git for Windows** — required to clone the repository and for CMake (`FetchContent`) to fetch Slint `v1.18.1` and Corrosion on the first build.
- **Windows PowerShell 5.1** (included with Windows) — required to run the helper scripts for the 32-bit build (`scripts/build-x86-dll.ps1`), portable packaging (`scripts/make-portable.ps1`), and SHA-256 hashing.

> **Note:** The first build of `TaraseoApp.exe` requires an internet connection so CMake and Cargo can download Slint `v1.18.1`, Corrosion, and Rust dependencies.

---

### Cloning the repository

Open PowerShell in the folder where you want to store the source code and clone the repository:

```powershell
git clone https://github.com/HaggiTlahuisca/taraseo.git
cd taraseo
```

The steps below refer to this `taraseo` directory (containing `README.md`, `LICENSE`, `ADDITIONAL_TERMS.md`, `scripts/`, and `src/`) as the **repository root**.

---

### Quick option: build everything in one step (`scripts\compilar-todo.ps1`)

If you prefer not to run each step manually or switch directories, run the all-in-one script from the **repository root** (it automatically loads the Visual Studio 2022 developer environment if not launched from Developer PowerShell):

```powershell
# Build everything for x64: TaraseoApp.exe, taraseo.x86.dll, core, MSI, portable ZIP, and SHA256SUMS.txt
.\scripts\compilar-todo.ps1

# Build all three architectures (x64, x86, and ARM64)
.\scripts\compilar-todo.ps1 -Arch all

# Rebuild only the native core and packages without rebuilding TaraseoApp.exe
.\scripts\compilar-todo.ps1 -SkipApp
```

All executables (`Taraseo.exe`, `TaraseoApp.exe`), MSI installers, portable ZIP packages, and `SHA256SUMS.txt` are written directly to `packages\` without duplicating executables in `src\bin\`.

If you prefer building each component separately, you can continue using the step-by-step instructions below.

---

### Step 1: Build the core (`Taraseo.dll`, `taraseo.x86.dll`, `Taraseo.exe`, and `ca.dll`)

Choose the method matching whether you installed **Visual Studio 2022** or **Build Tools for Visual Studio 2022**.

#### Option A: Using Visual Studio 2022 (IDE)

1. Open **Visual Studio 2022**.
2. Select **Open a project or solution** and open `src\Taraseo.sln` inside the repository root.
3. On the top toolbar, select the **release** configuration and **x64** platform.
4. Click **Build > Build Solution** (or press `Ctrl + Shift + B`).
   - This outputs `Taraseo.dll`, `Taraseo.exe`, and `ca.dll` to `src\bin\` (and automatically copies `Taraseo.exe` to `packages\`).
   - *(If the `setup` project warns because `taraseo.x86.dll` or `TaraseoApp.exe` does not exist yet, that is expected: build `dll`, `exe`, and `ca` first, then rebuild the installer at the end.)*
5. To build the 32-bit library (`src\bin\taraseo.x86.dll`, needed for 32-bit apps on 64-bit Windows), open **Developer PowerShell for VS 2022** from the Start menu, move to the **repository root**, and run:
   ```powershell
   cd C:\path\to\taraseo
   .\scripts\build-x86-dll.ps1
   ```

#### Option B: Using Build Tools for Visual Studio 2022 (command line)

1. Open the Start menu and launch **Developer PowerShell for VS 2022** (or **Developer Command Prompt for VS 2022**).
   - Use that shell instead of a regular PowerShell window so `msbuild`, `cl.exe`, and the Windows SDK paths are loaded automatically into `PATH`.
2. Move to the **repository root**:
   ```powershell
   cd C:\path\to\taraseo
   ```
3. Build the 32-bit library (`src\bin\taraseo.x86.dll`) first:
   ```powershell
   .\scripts\build-x86-dll.ps1
   ```
4. Build the main 64-bit binaries (`Taraseo.dll`, `Taraseo.exe`, and `ca.dll` in `src\bin\`; `Taraseo.exe` is also automatically copied to `packages\`):
   ```powershell
   msbuild src\Taraseo.sln "-t:dll;exe;ca" -m -p:Configuration=release -p:Platform=x64
   ```

---

### Step 2: Build the graphical interface (`src\bin\TaraseoApp.exe`)

1. Open **Developer PowerShell for VS 2022** (or a regular PowerShell window if `cmake`, `git`, `rustc`, and `cargo` are already on `PATH`).
2. Change into `src\settings` under the repository root:
   ```powershell
   cd C:\path\to\taraseo\src\settings
   ```
3. Configure the release preset (statically compiles Slint 1.18.1 with no external DLLs):
   ```powershell
   cmake --preset x64-release
   ```
   - *(Optional)* To point the update checker at your own GitHub fork, append `-DTARASEO_GITHUB_REPO=<owner>/taraseo` (default is `HaggiTlahuisca/taraseo`).
4. Build `TaraseoApp.exe` (the first run may take several minutes while Cargo builds Slint and its dependencies):
   ```powershell
   cmake --build --preset x64-release
   ```
5. Once complete, the executable will be located at `src\bin\TaraseoApp.exe` and automatically copied to `packages\TaraseoApp.exe`.

---

### Step 3: Package the portable edition (`.zip`)

Once `Taraseo.dll`, `taraseo.x86.dll`, `Taraseo.exe`, and `TaraseoApp.exe` are present in `src\bin\`:

1. Move to the **repository root** in PowerShell:
   ```powershell
   cd C:\path\to\taraseo
   ```
2. Run the portable packaging script (pass `-Arch x64`, `-Arch x86`, or `-Arch arm64`; defaults to `x64`):
   ```powershell
   .\scripts\make-portable.ps1 -Version 1.0.0 -Arch x64
   ```
   - This creates `packages\Taraseo-1.0.0-<arch>-portable.zip` including `LICENSE`, `ADDITIONAL_TERMS.md`, `PROVENANCE.md`, `README.md`, `README_EN.md`, `REUSE.toml`, and the `Licencias de terceros/` directory. *(On `x86`, `TaraseoApp.exe` is omitted because the GUI app is built for `x64` and runs under emulation on `ARM64`.)*

---

### Step 4: Package the `.msi` installer (if WiX Toolset is installed)

With all binaries built in `src\bin\`, generate `packages\Taraseo-1.0.0-x64.msi` from the **repository root** using either method:

- **With the WiX CLI script (`wix.exe` on `PATH`):**
  ```powershell
  cd C:\path\to\taraseo
  .\src\setup\build.cmd x64
  ```
- **With MSBuild (requires `.NET SDK`) from *Developer PowerShell for VS 2022*:**
  ```powershell
  cd C:\path\to\taraseo
  msbuild src\Taraseo.sln -t:setup -p:Configuration=release -p:Platform=x64 -p:RequireAppExe=true
  ```

---

### Step 5: Compute SHA-256 hashes and publish a release

1. From the **repository root** in PowerShell, compute SHA-256 hashes for the artifacts generated in `packages\`:
   ```powershell
   Get-FileHash .\packages\Taraseo-1.0.0-x64.msi -Algorithm SHA256
   Get-FileHash .\packages\Taraseo-1.0.0-x64-portable.zip -Algorithm SHA256
   ```
2. If you distribute package manager manifests, update the SHA-256 hashes in:
   - `packages/winget/Taraseo.Taraseo.yaml` (`InstallerUrl` and `InstallerSha256`)
   - `packages/choco/taraseo.nuspec` and `packages/choco/tools/chocolateyinstall.ps1` (`$url64` and `checksum64`)
   - `packages/scoop/Taraseo.json` (`url` and `hash`)
3. To publish on GitHub:
   - Create a new **Release** tagged `v1.0.0` at `https://github.com/HaggiTlahuisca/taraseo` and attach `Taraseo-1.0.0-x64.msi` and `Taraseo-1.0.0-x64-portable.zip`.
4. **Automated builds via GitHub Actions:**
   - `.github/workflows/build.yml` automatically builds `TaraseoApp.exe`, the core (`x64`, `x86`, and `ARM64`), the `.msi` installers, and the portable `.zip` packages (`x64`, `x86`, and `ARM64`) as downloadable artifacts on every `push` to `main`, `pull_request`, or manual run (`workflow_dispatch`).

---

### Optional tools

These components are **not required** to build and run Taraseo on `x64`; install them only if you need the corresponding feature:

- **WiX Toolset v5 or newer** (e.g., v5.0.2 or v7.x) — used strictly as an external packaging tool to build the `.msi` installer (`Taraseo-1.0.0-x64.msi`). Can be installed natively or as a .NET global tool (`dotnet tool install --global wix`).
- **.NET SDK 8.0 or newer** (**.NET 9.0 SDK** recommended) — needed only when installing WiX via `dotnet tool`, building `src/setup/wix/setup.wixproj` from MSBuild/Visual Studio, or building `src/tools/hash/hash.csproj`.
- **Visual Studio 2022 ARM64 component (`MSVC v143 - C++ ARM64/ARM64EC build tools`)** — needed only to compile Taraseo or ThorVG libraries for Windows on `ARM64`.
- **PowerShell 7 (`pwsh`)** — modern alternative to Windows PowerShell 5.1; useful to run maintenance and verification scripts in `scripts/` in the same environment used in CI.
- **`slint-tr-extractor` 1.18.1** (`cargo install slint-tr-extractor --version 1.18.1`) — needed only if you edit translatable strings in `.slint` UI files (`src/settings/ui/`) and regenerate `.pot`/`.po` templates via `scripts/update-translations.ps1`.
- **Rebuilding ThorVG (`src/3rdparty/thorvg/vc/thorvg.vcxproj`)** — prebuilt static libraries (`thorvg-x64.lib`, `thorvg-x86.lib`, and `thorvg-arm64.lib`) are already committed in `src/shared/Library/`. Rebuild this project in `Release` (`x64`, `Win32`, `ARM64`) only if you update or modify ThorVG's source code.

---

## Project structure

```text
Taraseo/
├── ADDITIONAL_TERMS.md          # Copyright notice, Section 7 additional terms, and CC BY-SA scope
├── LICENSE                      # Unmodified verbatim AGPL-3.0 text (FSF)
├── PROVENANCE.md                # File provenance and license log
├── README.md                    # Documentation in Spanish (CC-BY-SA-4.0)
├── README_EN.md                 # Documentation in English (CC-BY-SA-4.0)
├── REUSE.toml                   # SPDX tagging for visual assets and JSON files
├── .github/workflows/           # GitHub Actions workflows (build.yml)
├── Licencias de terceros/       # Full third-party license texts (10 files)
├── material visual Taraseo/     # Original visual assets, icons, and color palette
├── packages/                    # Base manifests for Chocolatey, Scoop, and WinGet
├── scripts/                     # PowerShell build, packaging, and verification scripts
├── templates/                   # Color, glyph, and theme templates
└── src/
    ├── Taraseo.sln              # Main Visual Studio 2022 solution
    ├── 3rdparty/                # Third-party libraries (Detours and ThorVG v1.1.4)
    ├── bin/                     # Default config (taraseo.nss), imports/, and snippets/
    ├── dll/                     # Context menu shell extension (Taraseo.dll)
    ├── exe/                     # Registration, launcher, and CLI binary (Taraseo.exe)
    ├── settings/                # Slint/C++ graphical settings app (TaraseoApp.exe)
    ├── setup/                   # Custom Spanish WiX installer (setup.wxs, ui.wxi) and custom action (ca)
    ├── shared/                  # Shared code, resources (Taraseo.rc, Taraseo.ttf), and libraries
    └── tools/                   # Helper tools for fonts, hashing, and versioning
```

---

## Licensing, source code, and provenance

- **Original Taraseo source code:** [AGPL-3.0-only](LICENSE), supplemented by the Section 7 additional terms in [ADDITIONAL_TERMS.md](ADDITIONAL_TERMS.md).
- **Original documentation and visual assets:** [CC-BY-SA-4.0](https://creativecommons.org/licenses/by-sa/4.0/legalcode), covering the exact file list in [ADDITIONAL_TERMS.md](ADDITIONAL_TERMS.md) and `REUSE.toml`.
- **Corresponding Source (AGPL-3.0 Section 6):** the Corresponding Source for each published release (`v1.0.0` and newer) is available at no charge from the same GitHub repository (`https://github.com/HaggiTlahuisca/taraseo`), together with the build and packaging scripts.
- **System libraries and external tools:** standard Windows libraries and the static MSVC CRT (`/MT`) fall under the System Libraries exception of AGPL-3.0 Section 1; WiX Toolset is used strictly as an external build-time packaging tool.
- **Third-party licenses:** full texts are stored in `Licencias de terceros/` (`LICENSE-Detours`, `LICENSE-doctest`, `LICENSE-fluentui-system-icons`, `LICENSE-nlohmann`, `LICENSE-rubicbg`, `LICENSE-Shell`, `LICENSE-Shell-pro`, `LICENSE-Slint`, `LICENSE-stb`, and `LICENSE-ThorVG`).
- **Provenance:** the origin and license of every derived or third-party file are recorded in [PROVENANCE.md](PROVENANCE.md).
