#include "AppLog.h"

#include "Text.h"

#include <windows.h>

#include <cstdint>
#include <atomic>
#include <cstdio>
#include <fstream>
#include <mutex>
#include <system_error>

namespace fs = std::filesystem;

namespace applog {

namespace {

// taraseo.log pasa a taraseo.log.1 al llegar a este tamaño (se conserva una copia anterior).
constexpr std::uintmax_t kMaxLogBytes = 1024 * 1024;
// La última acción guardada en el marcador de sesión es corta.
constexpr size_t kMaxActionBytes = 240;

std::mutex g_mutex;
fs::path g_preferred;
bool g_sessionActive = false;
std::atomic<bool> g_minidumpEnabled{ false };

void writeLocalMinidump(EXCEPTION_POINTERS *info)
{
    if (!g_minidumpEnabled.load(std::memory_order_relaxed) || !info)
        return;
    HMODULE dbghelp = LoadLibraryW(L"dbghelp.dll");
    if (!dbghelp)
        return;
    using MiniDumpWriteDumpFn = BOOL(WINAPI *)(HANDLE, DWORD, HANDLE, DWORD, void *, void *, void *);
    auto fn = reinterpret_cast<MiniDumpWriteDumpFn>(GetProcAddress(dbghelp, "MiniDumpWriteDump"));
    if (fn) {
        struct MinidumpExceptionInformation
        {
            DWORD ThreadId;
            EXCEPTION_POINTERS *ExceptionPointers;
            BOOL ClientPointers;
        };
        wchar_t appdata[MAX_PATH]{};
        DWORD len = GetEnvironmentVariableW(L"APPDATA", appdata, MAX_PATH);
        if (len > 0 && len < MAX_PATH) {
            fs::path dir = fs::path(appdata) / L"Taraseo";
            std::error_code ec;
            fs::create_directories(dir, ec);
            fs::path dumpPath = dir / L"volcado-taraseo.dmp";
            HANDLE h = CreateFileW(dumpPath.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (h != INVALID_HANDLE_VALUE) {
                MinidumpExceptionInformation mei{ GetCurrentThreadId(), info, FALSE };
                fn(GetCurrentProcess(), GetCurrentProcessId(), h, 0 /* MiniDumpNormal */, &mei, nullptr, nullptr);
                CloseHandle(h);
            }
        }
    }
    FreeLibrary(dbghelp);
} // protegido por g_mutex

bool canWriteBeside(const fs::path &logPath)
{
    HANDLE h = CreateFileW(logPath.c_str(), FILE_APPEND_DATA,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h != INVALID_HANDLE_VALUE) {
        CloseHandle(h);
        return true;
    }
    const DWORD err = GetLastError();
    if (err == ERROR_SHARING_VIOLATION)
        return true;
    if (err != ERROR_FILE_NOT_FOUND)
        return false;

    auto probe = logPath;
    probe += L"." + std::to_wstring(GetCurrentProcessId()) + L".probe";
    h = CreateFileW(probe.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                    FILE_ATTRIBUTE_TEMPORARY | FILE_ATTRIBUTE_HIDDEN | FILE_FLAG_DELETE_ON_CLOSE, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return false;
    CloseHandle(h);
    return true;
}

fs::path computePath()
{
    if (!g_preferred.empty())
        return g_preferred;

    wchar_t mod[MAX_PATH]{};
    const DWORD n = GetModuleFileNameW(nullptr, mod, MAX_PATH);
    if (n > 0 && n < MAX_PATH) {
        fs::path beside = fs::path(mod).parent_path() / L"taraseo.log";
        if (canWriteBeside(beside))
            return beside;
    }

    wchar_t local[MAX_PATH]{};
    const DWORD ln = GetEnvironmentVariableW(L"LOCALAPPDATA", local, MAX_PATH);
    if (ln > 0 && ln < MAX_PATH) {
        fs::path dir = fs::path(local) / L"Taraseo";
        CreateDirectoryW(dir.c_str(), nullptr);
        return dir / L"taraseo.log";
    }
    return L"taraseo.log";
}

std::wstring nowTimestamp()
{
    SYSTEMTIME st{};
    GetLocalTime(&st);
    wchar_t buf[32]{};
    swprintf_s(buf, L"%04u-%02u-%02u %02u:%02u:%02u", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    return buf;
}

// Si el registro está lleno, lo pasa a taraseo.log.1; la siguiente escritura crea uno nuevo.
// Los procesos que escriben abren el archivo con FILE_SHARE_DELETE, así que el cambio de
// nombre funciona aunque otro proceso lo tenga abierto.
void rotateIfBig(const fs::path &path)
{
    std::error_code ec;
    const auto size = fs::file_size(path, ec);
    if (ec || size < kMaxLogBytes)
        return;
    fs::path old = path;
    old += L".1";
    MoveFileExW(path.c_str(), old.c_str(), MOVEFILE_REPLACE_EXISTING);
}

// %APPDATA%\Taraseo\sesion-en-curso.txt (la carpeta de configuración del usuario).
fs::path markerPath()
{
    wchar_t appdata[MAX_PATH]{};
    const DWORD n = GetEnvironmentVariableW(L"APPDATA", appdata, MAX_PATH);
    if (n == 0 || n >= MAX_PATH)
        return {};
    return fs::path(appdata) / L"Taraseo" / L"sesion-en-curso.txt";
}

// Una sola línea, sin cortar un carácter UTF-8 por la mitad.
std::string shortAction(const std::string &text)
{
    std::string line = text;
    for (char &c : line) {
        if (c == '\r' || c == '\n')
            c = ' ';
    }
    if (line.size() <= kMaxActionBytes)
        return line;
    size_t cut = kMaxActionBytes;
    while (cut > 0 && (static_cast<unsigned char>(line[cut]) & 0xC0) == 0x80)
        --cut;
    return line.substr(0, cut);
}

// Reescribe el marcador con la última acción. El llamador tiene g_mutex.
void writeMarker(const std::string &lastAction)
{
    const fs::path marker = markerPath();
    if (marker.empty())
        return;
    std::error_code ec;
    fs::create_directories(marker.parent_path(), ec);
    std::ofstream out(marker, std::ios::binary | std::ios::trunc);
    if (out)
        out << shortAction(lastAction) << '\n';
}

// El llamador tiene g_mutex (o, tras un fallo, decidió escribir sin él).
void writeEntryLocked(const wchar_t *level, const std::string &message)
{
    const fs::path path = computePath();
    if (path.has_parent_path()) {
        std::error_code ec;
        fs::create_directories(path.parent_path(), ec);
    }
    rotateIfBig(path);

    bool created = false;
    HANDLE h = CreateFileW(path.c_str(), FILE_APPEND_DATA | SYNCHRONIZE,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, CREATE_NEW,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h != INVALID_HANDLE_VALUE) {
        created = true;
    } else {
        h = CreateFileW(path.c_str(), FILE_APPEND_DATA | SYNCHRONIZE,
                        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                        FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h == INVALID_HANDLE_VALUE)
            return;
    }

    DWORD written = 0;
    if (created) {
        const uint8_t bom[2] = { 0xFF, 0xFE };
        WriteFile(h, bom, 2, &written, nullptr);
    }

    std::wstring clean = text::widen(message);
    for (wchar_t &c : clean) {
        if (c == L'\r' || c == L'\n')
            c = L' ';
    }
    std::wstring line = L"\r\n" + nowTimestamp() + L" [" + level + L"] [TaraseoApp] " + clean;
    WriteFile(h, line.data(), DWORD(line.size() * sizeof(wchar_t)), &written, nullptr);
    CloseHandle(h);

    if (g_sessionActive)
        writeMarker(message);
}

void writeEntry(const wchar_t *level, const std::string &message)
{
    if (message.empty())
        return;
    std::lock_guard<std::mutex> lock(g_mutex);
    writeEntryLocked(level, message);
}

// Para el filtro de excepciones: si otro hilo tiene el cerrojo (quizá el que falló), no se
// espera a que lo suelte; se escribe igual, porque el proceso termina de todos modos.
void writeEntryAfterCrash(const wchar_t *level, const std::string &message)
{
    std::unique_lock<std::mutex> lock(g_mutex, std::try_to_lock);
    writeEntryLocked(level, message);
}

std::string hexText(unsigned long long value)
{
    char buf[32]{};
    std::snprintf(buf, sizeof buf, "0x%llX", value);
    return buf;
}

LONG WINAPI onUnhandledException(EXCEPTION_POINTERS *info)
{
    if (!info || !info->ExceptionRecord)
        return EXCEPTION_CONTINUE_SEARCH;
    const EXCEPTION_RECORD *rec = info->ExceptionRecord;

    std::string module = "desconocido";
    unsigned long long offset = 0;
    HMODULE mod = nullptr;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(rec->ExceptionAddress), &mod) &&
        mod) {
        wchar_t name[MAX_PATH]{};
        if (GetModuleFileNameW(mod, name, MAX_PATH) > 0)
            module = text::narrow(fs::path(name).filename().wstring());
        offset = reinterpret_cast<std::uintptr_t>(rec->ExceptionAddress) - reinterpret_cast<std::uintptr_t>(mod);
    }

    const std::string reason = "excepción no controlada " + hexText(rec->ExceptionCode) + " en " + module +
                               " (desplazamiento " + hexText(offset) + "); TaraseoApp se cierra";
    writeEntryAfterCrash(L"error", "[incidente] acción=cierre inesperado; motivo=" + reason);
    writeLocalMinidump(info);
    return EXCEPTION_CONTINUE_SEARCH;
}

} // namespace

fs::path resolvePath()
{
    std::lock_guard<std::mutex> lock(g_mutex);
    return computePath();
}

void setPreferredPath(const fs::path &path)
{
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!path.empty())
        g_preferred = path;
}

void info(const std::string &message) { writeEntry(L"info", message); }
void warning(const std::string &message) { writeEntry(L"warning", message); }
void error(const std::string &message) { writeEntry(L"error", message); }

void incident(bool isError, const std::string &action, const std::string &reason)
{
    writeEntry(isError ? L"error" : L"warning", "[incidente] acción=" + action + "; motivo=" + reason);
}

void installCrashHandler()
{
    SetUnhandledExceptionFilter(&onUnhandledException);
}

void setMinidumpEnabled(bool enabled)
{
    g_minidumpEnabled.store(enabled, std::memory_order_relaxed);
}

bool minidumpEnabled()
{
    return g_minidumpEnabled.load(std::memory_order_relaxed);
}

PreviousSession sessionBegin()
{
    std::lock_guard<std::mutex> lock(g_mutex);
    PreviousSession previous;
    const fs::path marker = markerPath();
    if (marker.empty())
        return previous;

    std::error_code ec;
    if (fs::is_regular_file(marker, ec)) {
        previous.abnormal = true;
        std::ifstream in(marker, std::ios::binary);
        std::getline(in, previous.lastAction);
        while (!previous.lastAction.empty() &&
               (previous.lastAction.back() == '\r' || previous.lastAction.back() == ' '))
            previous.lastAction.pop_back();
    }
    g_sessionActive = true;
    writeMarker("inicio de sesión");
    return previous;
}

void sessionEnd()
{
    std::lock_guard<std::mutex> lock(g_mutex);
    g_sessionActive = false;
    const fs::path marker = markerPath();
    if (marker.empty())
        return;
    std::error_code ec;
    fs::remove(marker, ec);
}

} // namespace applog
