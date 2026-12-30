#include "AppLog.h"

#include "Text.h"

#include <windows.h>

#include <cstdio>
#include <mutex>

namespace fs = std::filesystem;

namespace applog {

namespace {

std::mutex g_mutex;
fs::path g_preferred;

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

void writeEntry(const wchar_t *level, const std::string &message)
{
    if (message.empty())
        return;

    std::lock_guard<std::mutex> lock(g_mutex);
    const fs::path path = computePath();
    if (path.has_parent_path()) {
        std::error_code ec;
        fs::create_directories(path.parent_path(), ec);
    }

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

} // namespace applog
