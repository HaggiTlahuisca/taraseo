#include "ThaController.h"

#include "AppLog.h"
#include "Registry.h"
#include "Text.h"

#include <windows.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <memory>

namespace fs = std::filesystem;

namespace {

slint::SharedString ss(const std::string &s) { return slint::SharedString(std::string_view(s)); }

std::string toLowerAscii(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return char(std::tolower(c)); });
    return s;
}

bool serviceHasStartType(const std::wstring &serviceName, DWORD expectedStartType)
{
    SC_HANDLE scm = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT);
    if (!scm)
        return false;
    SC_HANDLE svc = OpenServiceW(scm, serviceName.c_str(), SERVICE_QUERY_CONFIG);
    if (!svc) {
        CloseServiceHandle(scm);
        return false;
    }
    DWORD needed = 0;
    QueryServiceConfigW(svc, nullptr, 0, &needed);
    bool matched = false;
    if (needed > 0) {
        std::vector<BYTE> buf(needed);
        auto *cfg = reinterpret_cast<QUERY_SERVICE_CONFIGW *>(buf.data());
        if (QueryServiceConfigW(svc, cfg, needed, &needed))
            matched = (cfg->dwStartType == expectedStartType);
    }
    CloseServiceHandle(svc);
    CloseServiceHandle(scm);
    return matched;
}

// Shared PowerShell helpers for THA tweaks (written to a temporary UTF-8 BOM script and deleted right after).
const char *kPsHelpers = R"PS(
$ErrorActionPreference = 'Continue'
function Set-TaraDword([string]$Path, [string]$Name, [int]$Value) {
    New-Item -Path $Path -Force | Out-Null
    New-ItemProperty -Path $Path -Name $Name -Value $Value -PropertyType DWord -Force | Out-Null
}
function Set-TaraString([string]$Path, [string]$Name, [string]$Value) {
    New-Item -Path $Path -Force | Out-Null
    New-ItemProperty -Path $Path -Name $Name -Value $Value -PropertyType String -Force | Out-Null
}
function Remove-TaraValue([string]$Path, [string]$Name) {
    if (Test-Path -LiteralPath $Path) {
        Remove-ItemProperty -LiteralPath $Path -Name $Name -ErrorAction SilentlyContinue
    }
}
function Set-TaraServices([string[]]$Names, [string]$StartupType) {
    foreach ($name in $Names) {
        $service = Get-Service -Name $name -ErrorAction SilentlyContinue
        if ($null -ne $service) {
            if ($service.Status -eq 'Running' -and $StartupType -eq 'Disabled') {
                Stop-Service -Name $name -Force -ErrorAction Continue
            }
            Set-Service -Name $name -StartupType $StartupType -ErrorAction Continue
        }
    }
}
function New-TaraObj([object[]]$Pairs) {
    $o = New-Object PSObject
    for ($i = 0; $i -lt $Pairs.Length; $i += 2) {
        Add-Member -InputObject $o -MemberType NoteProperty -Name $Pairs[$i] -Value $Pairs[$i + 1]
    }
    return $o
}
function New-TaraRestorePoint([string]$Desc) {
    Write-Host '============================================================' -ForegroundColor Cyan
    Write-Host ('Creando punto de restauracion del sistema: Taraseo THA - ' + $Desc + '...') -ForegroundColor Yellow
    Write-Host 'Por favor, espera a que termine este proceso.' -ForegroundColor Gray
    Write-Host '============================================================' -ForegroundColor Cyan
    try {
        Set-TaraDword 'HKLM:\SOFTWARE\Microsoft\Windows NT\CurrentVersion\SystemRestore' SystemRestorePointCreationFrequency 0
        Enable-ComputerRestore -Drive ($env:SystemDrive + '\') -ErrorAction SilentlyContinue
        Checkpoint-Computer -Description ('Taraseo THA: ' + $Desc) -RestorePointType 'MODIFY_SETTINGS' -ErrorAction Stop
        Write-Host 'Punto de restauracion creado correctamente.' -ForegroundColor Green
        return $true
    } catch {
        Write-Host ('AVISO: No se pudo crear el punto de restauracion: ' + $_.Exception.Message) -ForegroundColor Red
        return $false
    }
}
)PS";

struct RunResult
{
    bool started = false;
    bool cancelled = false;
    DWORD exitCode = 1;
    std::string error;
};

RunResult runPowerShellScript(const std::string &scriptUtf8, bool elevated, bool visible)
{
    static std::atomic<uint32_t> seq{ 0 };
    wchar_t tempDir[MAX_PATH]{};
    GetTempPathW(MAX_PATH, tempDir);
    const fs::path scriptPath =
        fs::path(tempDir) / (L"taraseo-tha-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
                             std::to_wstring(++seq) + L".ps1");

    {
        std::ofstream out(scriptPath, std::ios::binary | std::ios::trunc);
        if (!out)
            return { false, false, 1, "No se pudo crear el script temporal." };
        // UTF-8 BOM so Windows PowerShell 5.1 reads accents cleanly.
        const unsigned char bom[3] = { 0xEF, 0xBB, 0xBF };
        out.write(reinterpret_cast<const char *>(bom), 3);
        out.write(scriptUtf8.data(), std::streamsize(scriptUtf8.size()));
    }

    const std::wstring params = L"-NoProfile -ExecutionPolicy Bypass -File \"" + scriptPath.wstring() + L"\"";

    SHELLEXECUTEINFOW sei{};
    sei.cbSize = sizeof(sei);
    sei.fMask = SEE_MASK_NOCLOSEPROCESS;
    sei.lpVerb = elevated ? L"runas" : L"open";
    sei.lpFile = L"powershell.exe";
    sei.lpParameters = params.c_str();
    sei.nShow = visible ? SW_SHOWNORMAL : SW_HIDE;

    RunResult res;
    if (!ShellExecuteExW(&sei)) {
        const DWORD err = GetLastError();
        std::error_code ec;
        fs::remove(scriptPath, ec);
        res.cancelled = (err == ERROR_CANCELLED);
        res.error = res.cancelled ? "Operación cancelada por el usuario (UAC)."
                                  : ("No se pudo iniciar PowerShell (código " + std::to_string(err) + ").");
        return res;
    }

    res.started = true;
    if (sei.hProcess) {
        WaitForSingleObject(sei.hProcess, INFINITE);
        GetExitCodeProcess(sei.hProcess, &res.exitCode);
        CloseHandle(sei.hProcess);
    } else {
        res.exitCode = 0;
    }

    std::error_code ec;
    fs::remove(scriptPath, ec);
    return res;
}

RunResult launchTool(const std::wstring &exe, const std::wstring &args, bool elevated, bool hidden)
{
    SHELLEXECUTEINFOW sei{};
    sei.cbSize = sizeof(sei);
    sei.fMask = hidden ? SEE_MASK_NOCLOSEPROCESS : 0;
    sei.lpVerb = elevated ? L"runas" : L"open";
    sei.lpFile = exe.c_str();
    sei.lpParameters = args.empty() ? nullptr : args.c_str();
    sei.nShow = hidden ? SW_HIDE : SW_SHOWNORMAL;

    RunResult res;
    if (!ShellExecuteExW(&sei)) {
        const DWORD err = GetLastError();
        res.cancelled = (err == ERROR_CANCELLED);
        res.error = res.cancelled ? "Operación cancelada por el usuario (UAC)."
                                  : ("No se pudo ejecutar la herramienta (código " + std::to_string(err) + ").");
        return res;
    }
    res.started = true;
    if (hidden && sei.hProcess) {
        WaitForSingleObject(sei.hProcess, 15000);
        GetExitCodeProcess(sei.hProcess, &res.exitCode);
        CloseHandle(sei.hProcess);
    } else {
        if (sei.hProcess)
            CloseHandle(sei.hProcess);
        res.exitCode = 0;
    }
    return res;
}

} // namespace

ThaController::ThaController(slint::ComponentHandle<AppWindow> ui) : ui_(std::move(ui))
{
    initTweaks();

    const auto &st = ui_->global<ThaState>();
    auto cats = std::make_shared<slint::VectorModel<slint::SharedString>>(std::vector<slint::SharedString>{
        "Todas las categorías",
        "Herramientas del sistema",
        "Interfaz y personalización",
        "Rendimiento, red y energía",
        "Servicios y aplicaciones",
        "Privacidad, apariencia y menú Inicio",
        "Funciones de IA",
        "Notificaciones",
    });
    st.set_categories(cats);
    st.set_restore_point_done(registry::app::get(L"ThaRestorePointCreated").value_or(0) != 0);

    st.on_activated([this] { refreshStates(); });
    st.on_refresh([this] { refreshStates(); });
    st.on_search([this](const slint::SharedString &q) {
        search_ = std::string(q);
        publish();
    });
    st.on_set_category([this](int idx) {
        category_ = idx;
        ui_->global<ThaState>().set_category(idx);
        publish();
    });
    st.on_apply_tweak([this](const slint::SharedString &id) { onApplyClicked(std::string(id)); });
    st.on_revert_tweak([this](const slint::SharedString &id) { onRevertClicked(std::string(id)); });
    st.on_prompt_confirm([this](bool createPoint) {
        ui_->global<ThaState>().set_prompt_shown(false);
        const std::string id = pendingPromptId_;
        pendingPromptId_.clear();
        for (const auto &t : tweaks_) {
            if (t.id == id) {
                executeTweak(t, false, createPoint);
                break;
            }
        }
    });
    st.on_prompt_cancel([this] {
        ui_->global<ThaState>().set_prompt_shown(false);
        pendingPromptId_.clear();
    });
    st.on_dismiss_notice([this] {
        const auto &s = ui_->global<ThaState>();
        s.set_notice_kind("");
        s.set_notice_title("");
        s.set_notice_text("");
    });

    applied_.assign(tweaks_.size(), false);
    publish();
}

void ThaController::initTweaks()
{
    tweaks_.clear();
    auto add = [&](TweakDef d) { tweaks_.push_back(std::move(d)); };

    // 1. Herramientas del sistema
    add({ "regedit", 1, "Herramientas del sistema", "Editor del Registro",
          "Abre regedit.exe con privilegios de administrador para consultar o editar el Registro de Windows.",
          "Sistema", "blue", "Acceso directo", "neutral", 0, true, true, true, "Abrir", "",
          "", "", "none", L"", L"", L"" });

    add({ "cleanmgr", 1, "Herramientas del sistema", "Liberador de espacio en disco",
          "Abre el Liberador de espacio en disco de Windows (cleanmgr.exe) para limpiar archivos temporales.",
          "Mantenimiento", "green", "Almacenamiento", "neutral", 0, true, true, false, "Abrir", "",
          "", "", "none", L"", L"", L"" });

    add({ "flush_dns", 1, "Herramientas del sistema", "Vaciar caché DNS",
          "Ejecuta ipconfig /flushdns para limpiar la caché de resolución de nombres de red.",
          "Red", "blue", "Diagnóstico", "neutral", 0, true, false, true, "Ejecutar", "",
          "", "", "none", L"", L"", L"" });

    add({ "uac_reapply", 1, "Herramientas del sistema", "Reaplicar accesos sin UAC",
          "Repara y migra todos los accesos directos sin UAC registrados tras actualizaciones de programas. Los accesos en ProgramData (Menú Inicio de todos los usuarios) y en el escritorio público requieren permisos de administrador.",
          "Accesos sin UAC", "blue", "Administrador", "neutral", 0, true, false, true, "Reaplicar", "",
          "", "", "none", L"", L"", L"" });

    // 2. Interfaz y personalización (SIN Historial del portapapeles Win+V)
    add({ "a11y_hotkeys", 2, "Interfaz y personalización", "Desactivar teclas rápidas de accesibilidad",
          "Desactiva los atajos que abren Teclas especiales (Sticky), Teclas de filtro y Teclas de alternancia al pulsar Shift varias veces.",
          "Menos distracciones", "green", "Desactiva funciones", "amber", 1, false, false, false,
          "Aplicar", "Revertir",
          "Set-TaraString 'HKCU:\\Control Panel\\Accessibility\\StickyKeys' Flags '26'; "
          "Set-TaraString 'HKCU:\\Control Panel\\Accessibility\\Keyboard Response' Flags '2'; "
          "Set-TaraString 'HKCU:\\Control Panel\\Accessibility\\ToggleKeys' Flags '34'",
          "Set-TaraString 'HKCU:\\Control Panel\\Accessibility\\StickyKeys' Flags '510'; "
          "Set-TaraString 'HKCU:\\Control Panel\\Accessibility\\Keyboard Response' Flags '126'; "
          "Set-TaraString 'HKCU:\\Control Panel\\Accessibility\\ToggleKeys' Flags '62'",
          "hkcu-str", L"Control Panel\\Accessibility\\StickyKeys", L"Flags", L"26" });

    add({ "show_ext", 2, "Interfaz y personalización", "Mostrar extensiones de archivos",
          "Muestra siempre la extensión real de todos los archivos (.exe, .txt, .pdf) en el Explorador de Windows.",
          "Interfaz", "blue", "Seguridad", "green", 0, false, false, false,
          "Activar", "Ocultar",
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' HideFileExt 0",
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' HideFileExt 1",
          "hkcu-dword", L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"HideFileExt", L"0" });

    add({ "show_hidden", 2, "Interfaz y personalización", "Mostrar archivos ocultos",
          "Hace visibles los archivos y carpetas ocultos en el Explorador de archivos.",
          "Interfaz", "blue", "Explorador", "neutral", 0, false, false, false,
          "Activar", "Ocultar",
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' Hidden 1",
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' Hidden 2",
          "hkcu-dword", L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"Hidden", L"1" });

    add({ "clock_seconds", 2, "Interfaz y personalización", "Segundos en el reloj de la barra de tareas",
          "Muestra los segundos en el reloj del área de notificación de la barra de tareas.",
          "Interfaz", "blue", "Barra de tareas", "neutral", 0, false, false, false,
          "Activar", "Desactivar",
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' ShowSecondsInSystemClock 1",
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' ShowSecondsInSystemClock 0",
          "hkcu-dword", L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"ShowSecondsInSystemClock", L"1" });

    add({ "explorer_thispc", 2, "Interfaz y personalización", "Abrir el Explorador en Este equipo",
          "Configura el Explorador de archivos para abrirse directamente en Este equipo en lugar de Inicio / Acceso rápido.",
          "Interfaz", "blue", "Explorador", "neutral", 0, false, false, false,
          "Activar", "Volver a Inicio",
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' LaunchTo 1",
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' LaunchTo 2",
          "hkcu-dword", L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"LaunchTo", L"1" });

    add({ "dev_mode", 2, "Interfaz y personalización", "Modo de desarrollador",
          "Habilita el Modo de desarrollador de Windows para crear enlaces simbólicos sin elevación y depurar apps.",
          "Desarrollo", "blue", "Sistema", "amber", 1, false, false, true,
          "Activar", "Desactivar",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\AppModelUnlock' AllowDevelopmentWithoutDevLicense 1",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\AppModelUnlock' AllowDevelopmentWithoutDevLicense 0",
          "hklm-dword", L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\AppModelUnlock", L"AllowDevelopmentWithoutDevLicense", L"1" });

    add({ "sideload", 2, "Interfaz y personalización", "Aplicaciones de confianza (sideload)",
          "Permite instalar paquetes de aplicaciones firmados fuera de Microsoft Store (AllowAllTrustedApps).",
          "Desarrollo", "blue", "Sistema", "amber", 1, false, false, true,
          "Activar", "Desactivar",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\AppModelUnlock' AllowAllTrustedApps 1",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\AppModelUnlock' AllowAllTrustedApps 0",
          "hklm-dword", L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\AppModelUnlock", L"AllowAllTrustedApps", L"1" });

    add({ "long_paths", 2, "Interfaz y personalización", "Rutas largas de Windows (>260 caracteres)",
          "Elimina la limitación clásica de MAX_PATH (260 caracteres) en aplicaciones compatibles con rutas largas.",
          "Sistema", "green", "Archivos", "blue", 1, false, false, true,
          "Activar", "Desactivar",
          "Set-TaraDword 'HKLM:\\SYSTEM\\CurrentControlSet\\Control\\FileSystem' LongPathsEnabled 1",
          "Set-TaraDword 'HKLM:\\SYSTEM\\CurrentControlSet\\Control\\FileSystem' LongPathsEnabled 0",
          "hklm-dword", L"SYSTEM\\CurrentControlSet\\Control\\FileSystem", L"LongPathsEnabled", L"1" });

    add({ "battery_pct", 2, "Interfaz y personalización", "Porcentaje de batería (Windows 11)",
          "Muestra el porcentaje numérico junto al ícono de batería en la barra de tareas en versiones compatibles de Windows 11.",
          "Interfaz", "blue", "Energía", "neutral", 0, false, false, false,
          "Activar", "Desactivar",
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' IsBatteryPercentageEnabled 1",
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' IsBatteryPercentageEnabled 0",
          "hkcu-dword", L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced", L"IsBatteryPercentageEnabled", L"1" });

    add({ "numlock_boot", 2, "Interfaz y personalización", "Bloq Num (Num Lock) al arrancar",
          "Activa automáticamente la tecla Bloq Num tanto en la pantalla de inicio de sesión como al entrar al escritorio.",
          "Teclado", "blue", "Arranque", "neutral", 0, false, false, true,
          "Activar", "Desactivar",
          "Set-TaraString 'HKCU:\\Control Panel\\Keyboard' InitialKeyboardIndicators '2'; "
          "Set-TaraString 'Registry::HKEY_USERS\\.DEFAULT\\Control Panel\\Keyboard' InitialKeyboardIndicators '2'",
          "Set-TaraString 'HKCU:\\Control Panel\\Keyboard' InitialKeyboardIndicators '0'; "
          "Set-TaraString 'Registry::HKEY_USERS\\.DEFAULT\\Control Panel\\Keyboard' InitialKeyboardIndicators '0'",
          "hkcu-str", L"Control Panel\\Keyboard", L"InitialKeyboardIndicators", L"2" });

    // 3. Rendimiento, red y energía
    add({ "nic_power", 3, "Rendimiento, red y energía", "Desactivar ahorro de energía en adaptadores de red",
          "Establece PnPCapabilities=24 en las NIC físicas activas para evitar desconexiones o microcortes. Guarda respaldo automático en tha-nic-backup.json.",
          "Mejor red", "green", "Respaldo automático", "blue", 2, false, false, true,
          "Aplicar", "Restaurar respaldo",
          "$bkDir=Join-Path $env:APPDATA 'Taraseo'; New-Item -Path $bkDir -ItemType Directory -Force|Out-Null; "
          "$bkFile=Join-Path $bkDir 'tha-nic-backup.json'; $bk=New-Object System.Collections.ArrayList; "
          "Get-NetAdapter -Physical | Where-Object Status -ne 'Disabled' | ForEach-Object { "
          "$id=$_.PnPDeviceID; $dev='Registry::HKEY_LOCAL_MACHINE\\SYSTEM\\CurrentControlSet\\Enum\\'+$id; "
          "$driver=(Get-ItemProperty -LiteralPath $dev -Name Driver -ErrorAction SilentlyContinue).Driver; "
          "if ($driver -match '^\\{4d36e972-e325-11ce-bfc1-08002be10318\\}\\\\\\d{4}$') { "
          "$p='Registry::HKEY_LOCAL_MACHINE\\SYSTEM\\CurrentControlSet\\Control\\Class\\'+$driver; "
          "$prop=Get-ItemProperty -LiteralPath $p -Name PnPCapabilities -ErrorAction SilentlyContinue; "
          "$hasVal=($null -ne $prop); $origVal=if($hasVal){$prop.PnPCapabilities}else{$null}; "
          "[void]$bk.Add((New-TaraObj ('Name',$_.Name,'Path',$p,'Existed',$hasVal,'Value',$origVal))); "
          "Set-TaraDword $p PnPCapabilities 24 } }; "
          "if(-not (Test-Path $bkFile) -and $bk.Count -gt 0){ $bk | ConvertTo-Json -Depth 3 | Set-Content -LiteralPath $bkFile -Encoding UTF8 }",
          "$bkFile=Join-Path (Join-Path $env:APPDATA 'Taraseo') 'tha-nic-backup.json'; "
          "if(Test-Path $bkFile){ $items=Get-Content -LiteralPath $bkFile -Raw -Encoding UTF8 | ConvertFrom-Json; "
          "foreach($it in $items){ if($it.Existed){ Set-TaraDword $it.Path PnPCapabilities ([int]$it.Value) } else { Remove-TaraValue $it.Path PnPCapabilities } } }",
          "none", L"", L"", L"" });

    add({ "webdav_limit", 3, "Rendimiento, red y energía", "Elevar límite de archivos WebDAV a 4 GB",
          "Aumenta el límite de transferencia del cliente WebClient de 50 MB a 4 GB (0xFFFFFFFF) para evitar errores al copiar archivos grandes por WebDAV.",
          "Mejor red", "green", "WebClient", "blue", 1, false, false, true,
          "Aplicar", "Volver a 50 MB",
          "Set-TaraDword 'HKLM:\\SYSTEM\\CurrentControlSet\\Services\\WebClient\\Parameters' FileSizeLimitInBytes -1",
          "Set-TaraDword 'HKLM:\\SYSTEM\\CurrentControlSet\\Services\\WebClient\\Parameters' FileSizeLimitInBytes 50000000",
          "hklm-dword", L"SYSTEM\\CurrentControlSet\\Services\\WebClient\\Parameters", L"FileSizeLimitInBytes", L"4294967295" });

    add({ "wsearch", 3, "Rendimiento, red y energía", "Desactivar indexación de búsqueda (Windows Search)",
          "Detiene y deshabilita el servicio WSearch para reducir el uso constante de disco y CPU. Las búsquedas en el Explorador serán más lentas.",
          "Rendimiento", "green", "Desactiva funciones", "amber", 2, false, false, true,
          "Desactivar", "Reactivar",
          "Set-TaraServices 'WSearch' 'Disabled'",
          "Set-TaraServices 'WSearch' 'Automatic'",
          "svc-disabled", L"WSearch", L"", L"" });

    add({ "hibernate", 3, "Rendimiento, red y energía", "Desactivar hibernación",
          "Desactiva la hibernación (powercfg /hibernate off) y libera el espacio ocupado por hiberfil.sys en el disco del sistema.",
          "Almacenamiento", "green", "Energía", "amber", 1, false, false, true,
          "Desactivar", "Reactivar",
          "powercfg.exe /hibernate off",
          "powercfg.exe /hibernate on",
          "hklm-dword", L"SYSTEM\\CurrentControlSet\\Control\\Power", L"HibernateEnabled", L"0" });

    add({ "fast_startup", 3, "Rendimiento, red y energía", "Desactivar inicio rápido (Fast Startup)",
          "Desactiva HiberbootEnabled para que Windows realice apagados completos reales, evitando bloqueos en discos y dual-boot.",
          "Estabilidad", "green", "Energía", "blue", 1, false, false, true,
          "Desactivar", "Reactivar",
          "Set-TaraDword 'HKLM:\\SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Power' HiberbootEnabled 0",
          "Set-TaraDword 'HKLM:\\SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Power' HiberbootEnabled 1",
          "hklm-dword", L"SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Power", L"HiberbootEnabled", L"0" });

    // 4. Servicios y aplicaciones
    add({ "preinstalled_apps", 4, "Servicios y aplicaciones", "Bloquear sugerencias e instalaciones silenciosas",
          "Impide que Windows instale aplicaciones promocionadas o sugeridas en segundo plano a través de ContentDeliveryManager.",
          "Privacidad", "green", "Menos ruido", "blue", 1, false, false, false,
          "Bloquear", "Permitir",
          "$p='HKCU:\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\ContentDeliveryManager'; "
          "Set-TaraDword $p PreInstalledAppsEnabled 0; Set-TaraDword $p PreInstalledAppsEverEnabled 0; "
          "Set-TaraDword $p OemPreInstalledAppsEnabled 0; Set-TaraDword $p SilentInstalledAppsEnabled 0",
          "$p='HKCU:\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\ContentDeliveryManager'; "
          "Set-TaraDword $p PreInstalledAppsEnabled 1; Set-TaraDword $p PreInstalledAppsEverEnabled 1; "
          "Set-TaraDword $p OemPreInstalledAppsEnabled 1; Set-TaraDword $p SilentInstalledAppsEnabled 1",
          "hkcu-dword", L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\ContentDeliveryManager", L"SilentInstalledAppsEnabled", L"0" });

    add({ "legacy_services", 4, "Servicios y aplicaciones", "Desactivar servicios heredados no usados",
          "Deshabilita Fax, RemoteRegistry, RetailDemo, AJRouter, AppVClient, RemoteAccess y otros servicios heredados (CscService en Manual).",
          "Rendimiento", "green", "Servicios", "amber", 2, false, false, true,
          "Desactivar", "Restablecer a Manual",
          "Set-TaraServices ('Fax','RemoteRegistry','RetailDemo','AJRouter','shpamsvc','AppVClient','AssignedAccessManagerSvc','DialogBlockingService','UevAgentService','NetTcpPortSharing','RemoteAccess') 'Disabled'; "
          "Set-TaraServices 'CscService' 'Manual'",
          "Set-TaraServices ('Fax','RemoteRegistry','RetailDemo','AJRouter','shpamsvc','AppVClient','AssignedAccessManagerSvc','DialogBlockingService','UevAgentService','NetTcpPortSharing','RemoteAccess','CscService') 'Manual'",
          "svc-disabled", L"RemoteRegistry", L"", L"" });

    add({ "svc_print", 4, "Servicios y aplicaciones", "Desactivar servicios de impresión",
          "Deshabilita Spooler y PrintNotify. Útil solo si nunca imprimes ni usas impresoras virtuales PDF.",
          "Servicios", "amber", "Desactiva impresión", "red", 2, false, false, true,
          "Desactivar", "Poner en Manual",
          "Set-TaraServices ('Spooler','PrintNotify') 'Disabled'",
          "Set-TaraServices ('Spooler','PrintNotify') 'Manual'",
          "svc-disabled", L"Spooler", L"", L"" });

    add({ "svc_bluetooth", 4, "Servicios y aplicaciones", "Desactivar servicios de Bluetooth",
          "Deshabilita bthserv, BthAvctpSvc, BTAGService y BthHFSrv si tu equipo no utiliza dispositivos Bluetooth.",
          "Servicios", "amber", "Desactiva Bluetooth", "red", 2, false, false, true,
          "Desactivar", "Poner en Manual",
          "Set-TaraServices ('bthserv','BthAvctpSvc','BTAGService','BthHFSrv') 'Disabled'",
          "Set-TaraServices ('bthserv','BthAvctpSvc','BTAGService','BthHFSrv') 'Manual'",
          "svc-disabled", L"bthserv", L"", L"" });

    add({ "svc_xbox", 4, "Servicios y aplicaciones", "Desactivar servicios de Xbox",
          "Deshabilita XblAuthManager, XblGameSave, XboxGipSvc y XboxNetApiSvc si no usas juegos de Xbox/Game Pass.",
          "Servicios", "amber", "Desactiva Xbox", "amber", 2, false, false, true,
          "Desactivar", "Poner en Manual",
          "Set-TaraServices ('XblAuthManager','XblGameSave','XboxGipSvc','XboxNetApiSvc') 'Disabled'",
          "Set-TaraServices ('XblAuthManager','XblGameSave','XboxGipSvc','XboxNetApiSvc') 'Manual'",
          "svc-disabled", L"XblAuthManager", L"", L"" });

    add({ "svc_lan_upnp", 4, "Servicios y aplicaciones", "Desactivar uso compartido en LAN / UPnP",
          "Deshabilita LanmanServer, FDResPub, fdPHost, SSDPSRV, upnphost y WMPNetworkSvc. Afecta carpetas compartidas en red local.",
          "Red", "amber", "Desactiva LAN/UPnP", "red", 2, false, false, true,
          "Desactivar", "Poner en Manual",
          "Set-TaraServices ('LanmanServer','FDResPub','fdPHost','SSDPSRV','upnphost','WMPNetworkSvc') 'Disabled'",
          "Set-TaraServices ('LanmanServer','FDResPub','fdPHost','SSDPSRV','upnphost','WMPNetworkSvc') 'Manual'",
          "svc-disabled", L"SSDPSRV", L"", L"" });

    add({ "svc_biometry", 4, "Servicios y aplicaciones", "Desactivar servicio de Biometría",
          "Deshabilita WbioSrvc (huella digital / reconocimiento facial de Windows Hello).",
          "Servicios", "amber", "Desactiva Hello", "red", 2, false, false, true,
          "Desactivar", "Poner en Manual",
          "Set-TaraServices 'WbioSrvc' 'Disabled'",
          "Set-TaraServices 'WbioSrvc' 'Manual'",
          "svc-disabled", L"WbioSrvc", L"", L"" });

    add({ "svc_rdp", 4, "Servicios y aplicaciones", "Desactivar Escritorio remoto (RDP)",
          "Deshabilita TermService, UmRdpService y SessionEnv para bloquear conexiones entrantes de Escritorio remoto.",
          "Seguridad", "green", "Desactiva RDP", "amber", 2, false, false, true,
          "Desactivar", "Poner en Manual",
          "Set-TaraServices ('TermService','UmRdpService','SessionEnv') 'Disabled'",
          "Set-TaraServices ('TermService','UmRdpService','SessionEnv') 'Manual'",
          "svc-disabled", L"TermService", L"", L"" });

    add({ "edge_bg", 4, "Servicios y aplicaciones", "Desactivar Microsoft Edge en segundo plano",
          "Desactiva Startup Boost, el modo en segundo plano de Edge y establece edgeupdate/edgeupdatem en Manual.",
          "Rendimiento", "green", "Menor consumo RAM", "blue", 1, false, false, true,
          "Desactivar", "Revertir políticas",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Edge' StartupBoostEnabled 0; "
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Edge' BackgroundModeEnabled 0; "
          "Set-TaraServices ('edgeupdate','edgeupdatem') 'Manual'",
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Edge' StartupBoostEnabled; "
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Edge' BackgroundModeEnabled",
          "hklm-dword", L"SOFTWARE\\Policies\\Microsoft\\Edge", L"BackgroundModeEnabled", L"0" });

    add({ "ai_fabric", 4, "Servicios y aplicaciones", "AI Fabric (WSAIFabricSvc) en Manual",
          "Cambia el servicio WSAIFabricSvc de inicio automático a Manual sin deshabilitarlo y guarda respaldo en tha-aifabric-backup.json.",
          "Rendimiento", "green", "IA en segundo plano", "blue", 1, false, false, true,
          "Poner en Manual", "Restaurar",
          "$bkDir=Join-Path $env:APPDATA 'Taraseo'; New-Item -Path $bkDir -ItemType Directory -Force|Out-Null; "
          "$bkFile=Join-Path $bkDir 'tha-aifabric-backup.json'; "
          "$svc=Get-CimInstance Win32_Service | Where-Object Name -eq 'WSAIFabricSvc'; "
          "if($null -ne $svc -and -not (Test-Path $bkFile)){ New-TaraObj ('Name','WSAIFabricSvc','StartMode',$svc.StartMode) | ConvertTo-Json | Set-Content -LiteralPath $bkFile -Encoding UTF8 }; "
          "Set-TaraServices 'WSAIFabricSvc' 'Manual'",
          "$bkFile=Join-Path (Join-Path $env:APPDATA 'Taraseo') 'tha-aifabric-backup.json'; $mode='Automatic'; "
          "if(Test-Path $bkFile){ $saved=(Get-Content -LiteralPath $bkFile -Raw -Encoding UTF8 | ConvertFrom-Json).StartMode; "
          "if($saved -eq 'Auto'){ $mode='Automatic' } elseif($saved -eq 'Manual' -or $saved -eq 'Automatic'){ $mode=$saved } }; "
          "Set-TaraServices 'WSAIFabricSvc' $mode",
          "svc-manual", L"WSAIFabricSvc", L"", L"" });

    add({ "bloatware_appx", 4, "Servicios y aplicaciones", "Desinstalar aplicaciones preinstaladas (bloatware)",
          "Abre una lista interactiva con los paquetes AppX removibles del sistema para que elijas exactamente cuáles desinstalar.",
          "Limpieza", "blue", "Interactivo", "amber", 2, true, true, true,
          "Seleccionar apps…", "",
          "$pkgs=Get-AppxPackage | Where-Object { -not $_.IsFramework -and -not $_.NonRemovable -and $_.Name -notmatch '^(Microsoft\\.WindowsStore|Microsoft\\.DesktopAppInstaller|Microsoft\\.VCLibs|Microsoft\\.UI\\.Xaml|Microsoft\\.NET\\.Native|Microsoft\\.Services\\.Store)' } | Sort-Object Name | Select-Object Name,Version,Publisher,PackageFullName; "
          "if(-not $pkgs){ Write-Host 'No se encontraron paquetes AppX removibles.' -ForegroundColor Yellow } else { "
          "$sel=$pkgs | Out-GridView -Title 'Taraseo THA - Selecciona los paquetes AppX a desinstalar (Ctrl para varios)' -PassThru; "
          "if($sel){ foreach($p in $sel){ Write-Host ('Desinstalando: ' + $p.Name) -ForegroundColor Yellow; Remove-AppxPackage -Package $p.PackageFullName -ErrorAction Continue } } }",
          "", "none", L"", L"", L"" });

    // 5. Privacidad, apariencia y menú Inicio
    add({ "news_win11", 5, "Privacidad, apariencia y menú Inicio", "Desactivar Widgets / Noticias e Intereses (Win 11)",
          "Desactiva el panel de Widgets y noticias en la barra de tareas de Windows 11 mediante directiva del equipo.",
          "Privacidad", "green", "Menos ruido", "blue", 0, false, false, true,
          "Desactivar", "Reactivar",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Dsh' AllowNewsAndInterests 0",
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Dsh' AllowNewsAndInterests",
          "hklm-dword", L"SOFTWARE\\Policies\\Microsoft\\Dsh", L"AllowNewsAndInterests", L"0" });

    add({ "news_win10", 5, "Privacidad, apariencia y menú Inicio", "Desactivar Noticias e Intereses (Win 10)",
          "Desactiva el feed de Noticias e Intereses en la barra de tareas de Windows 10.",
          "Privacidad", "green", "Windows 10", "neutral", 0, false, false, true,
          "Desactivar", "Reactivar",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\Windows Feeds' EnableFeeds 0; "
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Feeds' ShellFeedsTaskbarViewMode 2",
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\Windows Feeds' EnableFeeds; "
          "Remove-TaraValue 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Feeds' ShellFeedsTaskbarViewMode",
          "hklm-dword", L"SOFTWARE\\Policies\\Microsoft\\Windows\\Windows Feeds", L"EnableFeeds", L"0" });

    add({ "telemetry", 5, "Privacidad, apariencia y menú Inicio", "Desactivar telemetría de Windows",
          "Desactiva directivas de telemetría, servicios (DiagTrack, dmwappushservice, DcpSvc) y tareas programadas de diagnóstico. Guarda respaldo en tha-telemetry-backup.json.",
          "Privacidad", "green", "Respaldo automático", "blue", 2, false, false, true,
          "Desactivar", "Restaurar respaldo",
          "$bkDir=Join-Path $env:APPDATA 'Taraseo'; New-Item -Path $bkDir -ItemType Directory -Force|Out-Null; "
          "$bkFile=Join-Path $bkDir 'tha-telemetry-backup.json'; "
          "$regSpecs=(('HKLM:\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Policies\\DataCollection','AllowTelemetry'),('HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\DataCollection','AllowTelemetry'),('HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\DataCollection','DoNotShowFeedbackNotifications'),('HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\DataCollection','AllowCommercialDataPipeline'),('HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\DataCollection','AllowDeviceNameInTelemetry'),('HKCU:\\SOFTWARE\\Microsoft\\Siuf\\Rules','NumberOfSIUFInPeriod'),('HKCU:\\SOFTWARE\\Microsoft\\Siuf\\Rules','PeriodInNanoSeconds'),('HKCU:\\Software\\Policies\\Microsoft\\Windows\\EdgeUI','DisableMFUTracking'),('HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\AppCompat','DisableInventory'),('HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\AppCompat','AITEnable'),('HKCU:\\SOFTWARE\\Policies\\Microsoft\\Assistance\\Client\\1.0','NoExplicitFeedback'),('HKCU:\\SOFTWARE\\Policies\\Microsoft\\Assistance\\Client\\1.0','NoActiveHelp'),('HKCU:\\SOFTWARE\\Microsoft\\Speech_OneCore\\Settings\\OnlineSpeechPrivacy','HasAccepted'),('HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced','Start_TrackProgs')); "
          "$svcNames=('DiagTrack','dmwappushservice','DcpSvc','diagnosticshub.standardcollector.service'); "
          "$tasks=('\\Microsoft\\Windows\\Application Experience\\Microsoft Compatibility Appraiser','\\Microsoft\\Windows\\Application Experience\\ProgramDataUpdater','\\Microsoft\\Windows\\Application Experience\\MareBackup','\\Microsoft\\Windows\\Application Experience\\StartupAppTask','\\Microsoft\\Windows\\Application Experience\\PcaPatchDbTask','\\Microsoft\\Windows\\Autochk\\Proxy','\\Microsoft\\Windows\\Customer Experience Improvement Program\\Consolidator','\\Microsoft\\Windows\\Customer Experience Improvement Program\\UsbCeip','\\Microsoft\\Windows\\Feedback\\Siuf\\DmClient','\\Microsoft\\Windows\\Feedback\\Siuf\\DmClientOnScenarioDownload'); "
          "if(-not (Test-Path $bkFile)){ "
          "$regBk=New-Object System.Collections.ArrayList; foreach($rs in $regSpecs){ $prop=Get-ItemProperty -LiteralPath $rs[0] -Name $rs[1] -ErrorAction SilentlyContinue; $ex=($null -ne $prop); [void]$regBk.Add((New-TaraObj ('Path',$rs[0],'Name',$rs[1],'Existed',$ex,'Value',$(if($ex){$prop.($rs[1])}else{$null})))) }; "
          "$svcBk=New-Object System.Collections.ArrayList; foreach($sn in $svcNames){ $sv=Get-CimInstance Win32_Service | Where-Object Name -eq $sn; if($null -ne $sv){ [void]$svcBk.Add((New-TaraObj ('Name',$sn,'StartMode',$sv.StartMode))) } }; "
          "$taskBk=New-Object System.Collections.ArrayList; foreach($t in $tasks){ $i=$t.LastIndexOf('\\'); $tp=$t.Substring(0,$i)+'\\'; $tn=$t.Substring($i+1); $st=Get-ScheduledTask -TaskPath $tp -TaskName $tn -ErrorAction SilentlyContinue; if($null -ne $st){ [void]$taskBk.Add((New-TaraObj ('Path',$tp,'Name',$tn,'State',[string]$st.State))) } }; "
          "New-TaraObj ('Registry',$regBk,'Services',$svcBk,'Tasks',$taskBk) | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath $bkFile -Encoding UTF8 }; "
          "$dc='HKLM:\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Policies\\DataCollection'; Set-TaraDword $dc AllowTelemetry 0; "
          "$dc='HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\DataCollection'; Set-TaraDword $dc AllowTelemetry 0; Set-TaraDword $dc DoNotShowFeedbackNotifications 1; Set-TaraDword $dc AllowCommercialDataPipeline 0; Set-TaraDword $dc AllowDeviceNameInTelemetry 0; "
          "Set-TaraDword 'HKCU:\\SOFTWARE\\Microsoft\\Siuf\\Rules' NumberOfSIUFInPeriod 0; Set-TaraDword 'HKCU:\\Software\\Policies\\Microsoft\\Windows\\EdgeUI' DisableMFUTracking 1; "
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\AppCompat' DisableInventory 1; Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\AppCompat' AITEnable 0; "
          "Set-TaraDword 'HKCU:\\SOFTWARE\\Policies\\Microsoft\\Assistance\\Client\\1.0' NoExplicitFeedback 1; Set-TaraDword 'HKCU:\\SOFTWARE\\Policies\\Microsoft\\Assistance\\Client\\1.0' NoActiveHelp 1; "
          "Set-TaraDword 'HKCU:\\SOFTWARE\\Microsoft\\Speech_OneCore\\Settings\\OnlineSpeechPrivacy' HasAccepted 0; Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' Start_TrackProgs 0; "
          "Remove-TaraValue 'HKCU:\\SOFTWARE\\Microsoft\\Siuf\\Rules' PeriodInNanoSeconds; Set-TaraServices $svcNames 'Disabled'; "
          "foreach($t in $tasks){ $i=$t.LastIndexOf('\\'); $tp=$t.Substring(0,$i); $tn=$t.Substring($i+1); Disable-ScheduledTask -TaskPath ($tp+'\\') -TaskName $tn -ErrorAction SilentlyContinue }",
          "$bkFile=Join-Path (Join-Path $env:APPDATA 'Taraseo') 'tha-telemetry-backup.json'; "
          "if(Test-Path $bkFile){ $bk=Get-Content -LiteralPath $bkFile -Raw -Encoding UTF8 | ConvertFrom-Json; "
          "foreach($r in $bk.Registry){ if($r.Existed){ Set-TaraDword $r.Path $r.Name ([int]$r.Value) } else { Remove-TaraValue $r.Path $r.Name } }; "
          "foreach($s in $bk.Services){ $m=if($s.StartMode -eq 'Auto'){'Automatic'}elseif($s.StartMode -eq 'Disabled'){'Disabled'}else{'Manual'}; Set-TaraServices $s.Name $m }; "
          "foreach($t in $bk.Tasks){ if($t.State -ne 'Disabled'){ Enable-ScheduledTask -TaskPath $t.Path -TaskName $t.Name -ErrorAction SilentlyContinue | Out-Null } } }",
          "hklm-dword", L"SOFTWARE\\Policies\\Microsoft\\Windows\\DataCollection", L"AllowTelemetry", L"0" });

    add({ "web_search_26h2", 5, "Privacidad, apariencia y menú Inicio", "Desactivar búsquedas web en menú Inicio (26H2+)",
          "Desactiva los resultados web en el cuadro de búsqueda del menú Inicio en Windows 11 26H2 y posteriores.",
          "Privacidad", "green", "Menú Inicio", "blue", 0, false, false, false,
          "Desactivar", "Revertir",
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\SearchSettings' IsGlobalWebSearchProviderToggleEnabled 0",
          "Remove-TaraValue 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\SearchSettings' IsGlobalWebSearchProviderToggleEnabled",
          "hkcu-dword", L"Software\\Microsoft\\Windows\\CurrentVersion\\SearchSettings", L"IsGlobalWebSearchProviderToggleEnabled", L"0" });

    add({ "web_search_legacy", 5, "Privacidad, apariencia y menú Inicio", "Desactivar búsquedas web en menú Inicio (Win 10/11)",
          "Impide que el menú Inicio envíe tus búsquedas locales a Bing en Windows 10 y Windows 11.",
          "Privacidad", "green", "Menú Inicio", "blue", 0, false, false, true,
          "Desactivar", "Revertir",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\Windows Search' ConnectedSearchUseWeb 0; "
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\Windows Search' DisableWebSearch 1",
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\Windows Search' ConnectedSearchUseWeb; "
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\Windows Search' DisableWebSearch",
          "hklm-dword", L"SOFTWARE\\Policies\\Microsoft\\Windows\\Windows Search", L"DisableWebSearch", L"1" });

    add({ "start_recs", 5, "Privacidad, apariencia y menú Inicio", "Ocultar recomendaciones del menú Inicio",
          "Oculta la sección de archivos y aplicaciones recomendadas en el menú Inicio de Windows 11 (22H2+).",
          "Menos ruido", "green", "Menú Inicio", "blue", 0, false, false, true,
          "Ocultar", "Mostrar",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\Explorer' HideRecommendedSection 1; "
          "Set-TaraDword 'HKCU:\\SOFTWARE\\Policies\\Microsoft\\Windows\\Explorer' HideRecommendedSection 1",
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\Explorer' HideRecommendedSection; "
          "Remove-TaraValue 'HKCU:\\SOFTWARE\\Policies\\Microsoft\\Windows\\Explorer' HideRecommendedSection",
          "hklm-dword", L"SOFTWARE\\Policies\\Microsoft\\Windows\\Explorer", L"HideRecommendedSection", L"1" });

    add({ "m365_ads", 5, "Privacidad, apariencia y menú Inicio", "Ocultar anuncios de Microsoft 365 en Configuración",
          "Oculta los banners promocionales de suscripción a Microsoft 365 y cuenta en la app de Configuración.",
          "Privacidad", "green", "Menos ruido", "blue", 0, false, false, true,
          "Ocultar", "Mostrar",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\CloudContent' DisableConsumerAccountStateContent 1",
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\CloudContent' DisableConsumerAccountStateContent",
          "hklm-dword", L"SOFTWARE\\Policies\\Microsoft\\Windows\\CloudContent", L"DisableConsumerAccountStateContent", L"1" });

    add({ "visual_fx", 5, "Privacidad, apariencia y menú Inicio", "Desactivar efectos visuales y transparencia",
          "Desactiva animaciones de la barra de tareas, transparencia de ventanas y Aero Peek para priorizar fluidez.",
          "Rendimiento", "green", "Apariencia", "neutral", 0, false, false, false,
          "Desactivar", "Restaurar",
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\VisualEffects' VisualFXSetting 3; "
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' TaskbarAnimations 0; "
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' ListviewShadow 0; "
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize' EnableTransparency 0; "
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\DWM' EnableAeroPeek 0",
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\VisualEffects' VisualFXSetting 0; "
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' TaskbarAnimations 1; "
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' ListviewShadow 1; "
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize' EnableTransparency 1; "
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\DWM' EnableAeroPeek 1",
          "hkcu-dword", L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", L"EnableTransparency", L"0" });

    add({ "store_openwith", 5, "Privacidad, apariencia y menú Inicio", "Desactivar sugerencias de Microsoft Store",
          "Evita que Windows sugiera buscar aplicaciones en Microsoft Store al abrir archivos sin programa asociado.",
          "Menos ruido", "green", "Explorador", "blue", 0, false, false, true,
          "Desactivar", "Revertir",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\Explorer' NoUseStoreOpenWith 1; "
          "Set-TaraDword 'HKCU:\\SOFTWARE\\Policies\\Microsoft\\Windows\\Explorer' NoUseStoreOpenWith 1",
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\Explorer' NoUseStoreOpenWith; "
          "Remove-TaraValue 'HKCU:\\SOFTWARE\\Policies\\Microsoft\\Windows\\Explorer' NoUseStoreOpenWith",
          "hklm-dword", L"SOFTWARE\\Policies\\Microsoft\\Windows\\Explorer", L"NoUseStoreOpenWith", L"1" });

    add({ "wu_pause", 5, "Privacidad, apariencia y menú Inicio", "Ampliar límite de pausa de Windows Update (3640 días)",
          "Extiende el máximo de días disponibles en Configuración > Windows Update > Pausar actualizaciones hasta 3640 días.",
          "Actualizaciones", "blue", "Control", "amber", 1, false, false, true,
          "Aplicar", "Revertir",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Microsoft\\WindowsUpdate\\UX\\Settings' FlightSettingsMaxPauseDays 3640",
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Microsoft\\WindowsUpdate\\UX\\Settings' FlightSettingsMaxPauseDays",
          "hklm-dword", L"SOFTWARE\\Microsoft\\WindowsUpdate\\UX\\Settings", L"FlightSettingsMaxPauseDays", L"3640" });

    // 6. Funciones de IA
    add({ "ai_recall", 6, "Funciones de IA", "Desactivar Windows Recall",
          "Desactiva el análisis de capturas de pantalla de Windows Recall mediante directivas de equipo y usuario.",
          "Privacidad", "green", "IA", "blue", 2, false, false, true,
          "Desactivar", "Revertir",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\WindowsAI' DisableAIDataAnalysis 1; "
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\WindowsAI' AllowRecallEnablement 0; "
          "Set-TaraDword 'HKCU:\\Software\\Policies\\Microsoft\\Windows\\WindowsAI' DisableAIDataAnalysis 1",
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\WindowsAI' DisableAIDataAnalysis; "
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\WindowsAI' AllowRecallEnablement; "
          "Remove-TaraValue 'HKCU:\\Software\\Policies\\Microsoft\\Windows\\WindowsAI' DisableAIDataAnalysis",
          "hklm-dword", L"SOFTWARE\\Policies\\Microsoft\\Windows\\WindowsAI", L"DisableAIDataAnalysis", L"1" });

    add({ "ai_clicktodo", 6, "Funciones de IA", "Desactivar Click to Do (Windows 11 24H2+)",
          "Desactiva la capa interactiva de IA Click to Do mediante directiva del sistema y del usuario.",
          "Privacidad", "green", "IA", "blue", 1, false, false, true,
          "Desactivar", "Revertir",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\WindowsAI' DisableClickToDo 1; "
          "Set-TaraDword 'HKCU:\\Software\\Policies\\Microsoft\\Windows\\WindowsAI' DisableClickToDo 1",
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\WindowsAI' DisableClickToDo; "
          "Remove-TaraValue 'HKCU:\\Software\\Policies\\Microsoft\\Windows\\WindowsAI' DisableClickToDo",
          "hklm-dword", L"SOFTWARE\\Policies\\Microsoft\\Windows\\WindowsAI", L"DisableClickToDo", L"1" });

    add({ "ai_copilot", 6, "Funciones de IA", "Desactivar Copilot de Windows",
          "Desactiva Windows Copilot, oculta su botón en la barra de tareas y bloquea su extensión de shell.",
          "Privacidad", "green", "IA", "blue", 1, false, false, true,
          "Desactivar", "Revertir",
          "Set-TaraDword 'HKCU:\\Software\\Policies\\Microsoft\\Windows\\WindowsCopilot' TurnOffWindowsCopilot 1; "
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' ShowCopilotButton 0; "
          "Set-TaraString 'HKLM:\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Shell Extensions\\Blocked' '{CB3B0003-8088-4EDE-8769-8B354AB2FF8C}' ''",
          "Remove-TaraValue 'HKCU:\\Software\\Policies\\Microsoft\\Windows\\WindowsCopilot' TurnOffWindowsCopilot; "
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced' ShowCopilotButton 1; "
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Shell Extensions\\Blocked' '{CB3B0003-8088-4EDE-8769-8B354AB2FF8C}'",
          "hkcu-dword", L"Software\\Policies\\Microsoft\\Windows\\WindowsCopilot", L"TurnOffWindowsCopilot", L"1" });

    add({ "ai_edge", 6, "Funciones de IA", "Desactivar funciones de IA de Microsoft Edge",
          "Desactiva Copilot en Edge, barra lateral, búsqueda con IA en historial, redacción en línea y temas generados por IA.",
          "Privacidad", "green", "IA", "blue", 1, false, false, true,
          "Desactivar", "Revertir",
          "$p='HKLM:\\SOFTWARE\\Policies\\Microsoft\\Edge'; Set-TaraDword $p CopilotCDPPageContext 0; Set-TaraDword $p CopilotPageContext 0; "
          "Set-TaraDword $p HubsSidebarEnabled 0; Set-TaraDword $p Microsoft365CopilotChatIconEnabled 0; Set-TaraDword $p EdgeEntraCopilotPageContext 0; "
          "Set-TaraDword $p EdgeHistoryAISearchEnabled 0; Set-TaraDword $p ComposeInlineEnabled 0; Set-TaraDword $p GenAILocalFoundationalModelSettings 1; "
          "Set-TaraDword $p NewTabPageBingChatEnabled 0; Set-TaraDword $p AIGenThemesEnabled 0",
          "('CopilotCDPPageContext','CopilotPageContext','HubsSidebarEnabled','Microsoft365CopilotChatIconEnabled','EdgeEntraCopilotPageContext','EdgeHistoryAISearchEnabled','ComposeInlineEnabled','GenAILocalFoundationalModelSettings','NewTabPageBingChatEnabled','AIGenThemesEnabled') | ForEach-Object { Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Edge' $_ }",
          "hklm-dword", L"SOFTWARE\\Policies\\Microsoft\\Edge", L"HubsSidebarEnabled", L"0" });

    add({ "ai_paint", 6, "Funciones de IA", "Desactivar funciones de IA de Paint",
          "Desactiva Cocreator, Relleno generativo, Creador de imágenes, Borrado generativo y Quitar fondo en Microsoft Paint.",
          "IA", "blue", "Menos ruido", "green", 1, false, false, true,
          "Desactivar", "Revertir",
          "$p='HKLM:\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Policies\\Paint'; "
          "Set-TaraDword $p DisableCocreator 1; Set-TaraDword $p DisableGenerativeFill 1; Set-TaraDword $p DisableImageCreator 1; "
          "Set-TaraDword $p DisableGenerativeErase 1; Set-TaraDword $p DisableRemoveBackground 1",
          "('DisableCocreator','DisableGenerativeFill','DisableImageCreator','DisableGenerativeErase','DisableRemoveBackground') | ForEach-Object { Remove-TaraValue 'HKLM:\\SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Policies\\Paint' $_ }",
          "hklm-dword", L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Policies\\Paint", L"DisableCocreator", L"1" });

    add({ "ai_notepad", 6, "Funciones de IA", "Desactivar funciones de IA de Bloc de notas",
          "Desactiva las funciones de reescritura y generación por IA en el Bloc de notas de Windows 11.",
          "IA", "blue", "Menos ruido", "green", 1, false, false, true,
          "Desactivar", "Revertir",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\WindowsNotepad' DisableAIFeatures 1",
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\WindowsNotepad' DisableAIFeatures",
          "hklm-dword", L"SOFTWARE\\Policies\\WindowsNotepad", L"DisableAIFeatures", L"1" });

    // 7. Notificaciones
    add({ "toast_user", 7, "Notificaciones", "Desactivar notificaciones toast del usuario",
          "Desactiva las notificaciones emergentes y de pantalla de bloqueo para el usuario actual.",
          "Notificaciones", "blue", "Enfoque", "green", 0, false, false, false,
          "Desactivar", "Reactivar",
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\PushNotifications' ToastEnabled 0; "
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\PushNotifications' LockScreenToastEnabled 0",
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\PushNotifications' ToastEnabled 1; "
          "Set-TaraDword 'HKCU:\\Software\\Microsoft\\Windows\\CurrentVersion\\PushNotifications' LockScreenToastEnabled 1",
          "hkcu-dword", L"Software\\Microsoft\\Windows\\CurrentVersion\\PushNotifications", L"ToastEnabled", L"0" });

    add({ "toast_policy_user", 7, "Notificaciones", "Política de notificaciones toast (usuario actual)",
          "Bloquea de forma amplia las notificaciones emergentes de aplicaciones mediante directiva del usuario actual.",
          "Notificaciones", "blue", "Directiva", "neutral", 0, false, false, false,
          "Desactivar", "Restaurar",
          "Set-TaraDword 'HKCU:\\Software\\Policies\\Microsoft\\Windows\\PushNotifications' NoToastApplicationNotification 1; "
          "Set-TaraDword 'HKCU:\\Software\\Policies\\Microsoft\\Windows\\PushNotifications' NoToastApplicationNotificationOnLockScreen 1",
          "Remove-TaraValue 'HKCU:\\Software\\Policies\\Microsoft\\Windows\\PushNotifications' NoToastApplicationNotification; "
          "Remove-TaraValue 'HKCU:\\Software\\Policies\\Microsoft\\Windows\\PushNotifications' NoToastApplicationNotificationOnLockScreen",
          "hkcu-dword", L"Software\\Policies\\Microsoft\\Windows\\PushNotifications", L"NoToastApplicationNotification", L"1" });

    add({ "toast_policy_machine", 7, "Notificaciones", "Política de notificaciones toast (todos los usuarios)",
          "Bloquea las notificaciones emergentes de aplicaciones para todos los usuarios del equipo mediante directiva.",
          "Notificaciones", "blue", "Equipo", "neutral", 0, false, false, true,
          "Desactivar", "Restaurar",
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\PushNotifications' NoToastApplicationNotification 1; "
          "Set-TaraDword 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\PushNotifications' NoToastApplicationNotificationOnLockScreen 1",
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\PushNotifications' NoToastApplicationNotification; "
          "Remove-TaraValue 'HKLM:\\SOFTWARE\\Policies\\Microsoft\\Windows\\PushNotifications' NoToastApplicationNotificationOnLockScreen",
          "hklm-dword", L"SOFTWARE\\Policies\\Microsoft\\Windows\\PushNotifications", L"NoToastApplicationNotification", L"1" });
}

bool ThaController::isApplied(const TweakDef &def) const
{
    if (def.checkKind == "hkcu-dword") {
        auto v = registry::readDword(HKEY_CURRENT_USER, def.checkPath.c_str(), def.checkName.c_str());
        return v.has_value() && std::to_wstring(*v) == def.checkExpected;
    }
    if (def.checkKind == "hklm-dword") {
        auto v = registry::readDword(HKEY_LOCAL_MACHINE, def.checkPath.c_str(), def.checkName.c_str());
        return v.has_value() && std::to_wstring(*v) == def.checkExpected;
    }
    if (def.checkKind == "hkcu-str") {
        auto v = registry::readString(HKEY_CURRENT_USER, def.checkPath.c_str(), def.checkName.c_str());
        return v.has_value() && *v == def.checkExpected;
    }
    if (def.checkKind == "svc-disabled")
        return serviceHasStartType(def.checkPath, SERVICE_DISABLED);
    if (def.checkKind == "svc-manual")
        return serviceHasStartType(def.checkPath, SERVICE_DEMAND_START);
    return false;
}

void ThaController::refreshStates()
{
    if (busy_)
        return;
    worker_.post([this] {
        std::vector<bool> states(tweaks_.size(), false);
        for (size_t i = 0; i < tweaks_.size(); ++i)
            states[i] = isApplied(tweaks_[i]);
        slint::invoke_from_event_loop([this, states = std::move(states)]() mutable {
            applied_ = std::move(states);
            publish();
        });
    });
}

void ThaController::publish()
{
    const std::string needle = toLowerAscii(search_);
    std::vector<ThaTweakRow> filtered;
    filtered.reserve(tweaks_.size());

    for (size_t i = 0; i < tweaks_.size(); ++i) {
        const auto &t = tweaks_[i];
        if (category_ > 0 && t.category != category_)
            continue;
        if (!needle.empty()) {
            const std::string hay = toLowerAscii(t.title + " " + t.description + " " + t.categoryLabel + " " + t.tag1 + " " + t.tag2);
            if (hay.find(needle) == std::string::npos)
                continue;
        }
        const bool isApp = i < applied_.size() && applied_[i];
        ThaTweakRow row{};
        row.id = ss(t.id);
        row.category = t.category;
        row.category_label = ss(t.categoryLabel);
        row.title = ss(t.title);
        row.description = ss(t.description);
        row.tag1 = ss(t.tag1);
        row.tag1_kind = ss(t.tag1Kind);
        row.tag2 = ss(t.tag2);
        row.tag2_kind = ss(t.tag2Kind);
        row.risk = t.risk;
        row.applied = isApp;
        row.status_text = ss(t.isTool ? "Herramienta" : (isApp ? "Aplicado" : "Predeterminado"));
        row.apply_label = ss(t.applyLabel);
        row.revert_label = ss(t.revertLabel);
        row.can_revert = !t.revertScript.empty();
        row.is_tool = t.isTool;
        row.needs_admin = t.needsAdmin;
        filtered.push_back(std::move(row));
    }

    std::vector<ThaPairRow> pairs;
    pairs.reserve((filtered.size() + 1) / 2);
    for (size_t i = 0; i < filtered.size(); i += 2) {
        ThaPairRow p{};
        p.has_left = true;
        p.left = filtered[i];
        if (i + 1 < filtered.size()) {
            p.has_right = true;
            p.right = filtered[i + 1];
        }
        pairs.push_back(std::move(p));
    }

    const auto &st = ui_->global<ThaState>();
    st.set_pairs(std::make_shared<slint::VectorModel<ThaPairRow>>(std::move(pairs)));
    st.set_visible_count(int(filtered.size()));
    st.set_total_count(int(tweaks_.size()));
}

void ThaController::onApplyClicked(const std::string &id)
{
    if (busy_)
        return;
    for (const auto &t : tweaks_) {
        if (t.id != id)
            continue;
        if (t.risk >= 1) {
            const bool alreadyCreated = registry::app::get(L"ThaRestorePointCreated").value_or(0) != 0;
            if (!alreadyCreated) {
                // First risky change ever: automatically create a system restore point!
                executeTweak(t, false, true);
            } else {
                // Subsequent risky changes: show popup alert asking whether to create one or not.
                pendingPromptId_ = id;
                const auto &st = ui_->global<ThaState>();
                st.set_prompt_title("Punto de restauración del sistema");
                st.set_prompt_text(ss("Ya se creó un punto de restauración anteriormente. ¿Deseas crear uno nuevo antes de aplicar «" +
                                      t.title + "»?"));
                st.set_prompt_shown(true);
            }
            return;
        }
        executeTweak(t, false, false);
        return;
    }
}

void ThaController::onRevertClicked(const std::string &id)
{
    if (busy_)
        return;
    for (const auto &t : tweaks_) {
        if (t.id == id && !t.revertScript.empty()) {
            executeTweak(t, true, false);
            return;
        }
    }
}

void ThaController::executeTweak(const TweakDef &def, bool revert, bool createRestorePoint)
{
    busy_ = true;
    const auto &st = ui_->global<ThaState>();
    st.set_busy(true);
    st.set_busy_label(ss(createRestorePoint ? "Creando punto de restauración y aplicando…"
                                            : (revert ? "Revirtiendo ajuste…" : "Aplicando ajuste…")));
    st.set_notice_kind("");
    st.set_notice_title("");
    st.set_notice_text("");

    const std::string actionVerb = revert ? "Revertir" : "Aplicar";
    applog::info("THA [" + actionVerb + "] iniciando '" + def.title + "' (id=" + def.id +
                 ", puntoRestauracion=" + (createRestorePoint ? "si" : "no") + ")");

    worker_.post([this, def, revert, createRestorePoint, actionVerb] {
        RunResult res;
        if (def.id == "regedit") {
            res = launchTool(L"regedit.exe", L"", true, false);
        } else if (def.id == "cleanmgr") {
            res = launchTool(L"cleanmgr.exe", L"", false, false);
        } else if (def.id == "flush_dns") {
            res = launchTool(L"ipconfig.exe", L"/flushdns", true, true);
        } else if (def.id == "uac_reapply") {
            wchar_t mod[MAX_PATH]{};
            DWORD n = ::GetModuleFileNameW(nullptr, mod, MAX_PATH);
            std::wstring exe = L"Taraseo.exe";
            if (n > 0 && n < MAX_PATH) {
                std::wstring dir(mod, n);
                auto slash = dir.find_last_of(L"\\/");
                if (slash != std::wstring::npos)
                    exe = dir.substr(0, slash + 1) + L"Taraseo.exe";
            }
            res = launchTool(exe, L"-uac-repair:migrate", true, true);
        } else {
            std::string body = kPsHelpers;
            if (createRestorePoint) {
                body += "\n$null = New-TaraRestorePoint '" + def.id + "'\n";
            }
            body += "\n" + (revert ? def.revertScript : def.applyScript) + "\n";
            const bool elevated = def.needsAdmin || createRestorePoint;
            const bool visible = def.interactive || createRestorePoint;
            res = runPowerShellScript(body, elevated, visible);
        }

        const bool ok = res.started && !res.cancelled && res.exitCode == 0;
        if (ok && createRestorePoint)
            registry::app::set(L"ThaRestorePointCreated", 1);

        if (res.cancelled) {
            applog::warning("THA [" + actionVerb + "] cancelado por el usuario: " + def.title);
        } else if (ok) {
            applog::info("THA [" + actionVerb + "] completado correctamente: " + def.title);
        } else {
            applog::error("THA [" + actionVerb + "] fallo en '" + def.title + "': " +
                          (res.error.empty() ? ("exitCode=" + std::to_string(res.exitCode)) : res.error));
        }

        slint::invoke_from_event_loop([this, def, revert, createRestorePoint, res, ok] {
            busy_ = false;
            const auto &s = ui_->global<ThaState>();
            s.set_busy(false);
            s.set_busy_label("");
            if (ok && createRestorePoint)
                s.set_restore_point_done(true);

            if (res.cancelled) {
                s.set_notice_kind("info");
                s.set_notice_title("Operación cancelada");
                s.set_notice_text(ss("No se realizó ningún cambio en «" + def.title + "»."));
            } else if (ok) {
                s.set_notice_kind("ok");
                s.set_notice_title(ss(revert ? "Ajuste revertido" : "Cambio aplicado"));
                s.set_notice_text(ss("«" + def.title + "» se completó correctamente." +
                                     (createRestorePoint ? " Se creó un punto de restauración antes del cambio." : "")));
            } else {
                s.set_notice_kind("error");
                s.set_notice_title("No se pudo completar el ajuste");
                s.set_notice_text(ss("Error en «" + def.title + "»: " +
                                     (res.error.empty() ? ("PowerShell terminó con código " + std::to_string(res.exitCode)) : res.error)));
            }
            refreshStates();
        });
    });
}
