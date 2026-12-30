#define VC_EXTRALEAN
//#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shlwapi.h>
#include <msi.h>
#include <msiquery.h>
#include <string>
#include <vector>
#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "msi.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "user32.lib")

template<typename ... Args>
static void log(const char *format, Args ... args)
{
	/*
	using ___snprintfFT = size_t(__stdcall *)(char *, size_t, const char *, Args... args);
	if(auto hm = ::GetModuleHandleW(L"msvcrt.dll"); hm)
	{
		auto ___snprintf = (___snprintfFT)::GetProcAddress(hm, "_snprintf");
		if(___snprintf)
		{
			auto size = ___snprintf(nullptr, 0, format, args ...);
			if(size > 0)
			{
				std::string buf(size, '\0');
				___snprintf(buf.data(), size, format, args ...);
				::OutputDebugStringA(buf.c_str());
			}
		}
	}
	*/
	auto size = ::_snprintf(nullptr, 0, format, args ...);
	if(size > 0)
	{
		std::string buf(size, '\0');
		::_snprintf(buf.data(), size, format, args ...);
		::OutputDebugStringA(buf.c_str());
	}
}

struct MSI
{
	MSIHANDLE hInstall = 0;

	MSI(MSIHANDLE hInstall = 0)
		: hInstall{ hInstall }
	{
	}

	bool get(const wchar_t *name, std::wstring &value) const
	{
		if(hInstall && name != nullptr)
		{
			DWORD length = 0;
			auto hr = ::MsiGetPropertyW(hInstall, name, nullptr, &length);
			if(length > 0)
			{
				value.resize(length++);
				hr = ::MsiGetPropertyW(hInstall, name, value.data(), &length);
				return true;
			}
		}
		return false;
	}


	std::wstring InstallFolder()
	{
		std::wstring result;
		get(L"INSTALLFOLDER", result);
		return std::move(result);
	}

	std::wstring ProductCode()
	{
		std::wstring result;
		get(L"ProductCode", result);
		return std::move(result);
	}

	bool set(const wchar_t *name, const wchar_t *value) const
	{
		if(hInstall && name != nullptr)
		{
			return ERROR_SUCCESS == ::MsiSetPropertyW(hInstall, name, value);
		}
		return false;
	}
};

bool streq(const std::wstring &s1, const wchar_t *s2)
{
	return ::memicmp(s1.c_str(), s2, s1.size() * sizeof(wchar_t)) == 0;
}

#undef ShellExecute

constexpr auto FILEEXE = L"taraseo.exe";
constexpr auto FILEDLL = L"taraseo.dll";
// The 32-bit copy of the x64 package, loaded by 32-bit programs.
constexpr auto FILEDLL32 = L"taraseo.x86.dll";
constexpr auto FILEOLD = L"shell.old";
constexpr auto FILECONFIG = L"taraseo.nss";
constexpr auto FILECONFIGBACKUP = L"taraseo.nss.upgrade";
constexpr auto FILECONFIGSTOCK = L"taraseo.nss.stock-new";

// Set by the immediate Update action when it saved taraseo.nss in this session;
// the restore actions in setup.wxs are conditioned on it, so a backup left
// behind by an earlier upgrade is never resurrected over a newer config.
constexpr auto PROPCONFIGSAVED = L"SHELLCONFIGSAVED";

constexpr auto upgrading = L"UPGRADINGPRODUCTCODE";

/*
	Taraseo (TaraseoApp.exe) can be running in the system tray,
	and Windows starts it at sign-in through a per-user Run entry. Its hidden
	window (src/settings/src/TrayIcon.h) ends the app on APPMSGQUIT, so setup can
	replace or remove the exe without a "files in use" prompt.
*/
constexpr auto APPEXE = L"TaraseoApp.exe";
constexpr auto APPWINDOWCLASS = L"Taraseo.TaraseoApp.Instance";
constexpr auto LEGACYAPPWINDOWCLASS = L"Nilesoft.ShellPro.Instance";
constexpr auto UPGRADECODE_LEGACY = L"{7BCA6512-254B-456F-8F08-AAD7508BEE00}";
constexpr auto UPGRADECODE_TARASEO = L"{9D4E7A21-6C38-4F1B-9A5E-2B8C4E10F7A1}";
constexpr auto CLSID_INPROC_KEY = L"Software\\Classes\\CLSID\\{BAE3934B-8A6A-4BFB-81BD-3FC599A1BAF1}\\InprocServer32";
constexpr UINT APPMSGQUIT = WM_APP + 3;
constexpr auto APPRUNKEY = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
constexpr auto APPRUNVALUE = L"Taraseo";
// Set by the immediate Update action when it closed the app; Install starts it
// again, in the tray.
constexpr auto PROPAPPCLOSED = L"SHELLPROAPPCLOSED";

static bool CloseWindowByClass(const wchar_t *window_class)
{
	bool closed = false;
	for(int tries = 0; tries < 3; tries++)
	{
		HWND hwnd = ::FindWindowW(window_class, nullptr);
		if(!hwnd)
			break;
		DWORD pid = 0;
		::GetWindowThreadProcessId(hwnd, &pid);
		HANDLE process = ::OpenProcess(SYNCHRONIZE, FALSE, pid);
		::PostMessageW(hwnd, APPMSGQUIT, 0, 0);
		if(process)
		{
			::WaitForSingleObject(process, 10000);
			::CloseHandle(process);
		}
		else
			::Sleep(1000);
		closed = true;
	}
	return closed;
}

static bool CloseRunningApp()
{
	return CloseWindowByClass(APPWINDOWCLASS);
}

// The current user's Run entry, when it starts this installation's app.
static void RemoveRunEntry(std::wstring install_folder)
{
	if(install_folder.empty())
		return;
	if(install_folder.back() != L'\\')
		install_folder += L'\\';
	wchar_t value[2 * MAX_PATH]{};
	DWORD size = sizeof(value);
	if(ERROR_SUCCESS != ::RegGetValueW(HKEY_CURRENT_USER, APPRUNKEY, APPRUNVALUE, RRF_RT_REG_SZ, nullptr, value, &size))
		return;
	const wchar_t *program = value[0] == L'"' ? value + 1 : value;
	if(::_wcsnicmp(program, install_folder.c_str(), install_folder.size()) == 0)
		::RegDeleteKeyValueW(HKEY_CURRENT_USER, APPRUNKEY, APPRUNVALUE);
}

BOOL ShellExec(const wchar_t *file, const wchar_t *parameters, const wchar_t *directory, bool run_as_admin = false, int nshow = SW_NORMAL, bool wait = false)
{
	SHELLEXECUTEINFOW sei = { };
	sei.cbSize = sizeof(SHELLEXECUTEINFO);
	sei.fMask = SEE_MASK_FLAG_NO_UI | (wait ? SEE_MASK_NOCLOSEPROCESS : 0);
	sei.lpFile = file;
	sei.lpVerb = run_as_admin ? L"runas" : nullptr;
	sei.lpParameters = parameters;
	sei.lpDirectory = directory;
	sei.nShow = nshow;

	auto res = ::ShellExecuteExW(&sei) || (wait && !sei.hProcess);
	if(!res)
		return res;

	if(!wait)
		return res;

	// Wait until child process exits.
	MSG msg;
	DWORD dw;
	while(wait)
	{
		dw = ::MsgWaitForMultipleObjects(1, &sei.hProcess, FALSE, INFINITE, QS_ALLINPUT);
		if(dw != WAIT_OBJECT_0 + 1)
		{
			// unexpected failure
			wait = false;
			break;
		}
		else while(::PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))  // we have a message - peek and dispatch it
		{
			if(msg.message == WM_QUIT)
			{
				wait = false;
				break;
			}
			::DispatchMessageW(&msg);
		}
	}
	::CloseHandle(sei.hProcess);
	return res;
}

/*
static BOOL ProcessStart(const wchar_t *application, const wchar_t *parameters, const wchar_t *directory = nullptr, bool wait = false, int showCmd = SW_SHOWNORMAL)
{
	PROCESS_INFORMATION processInfo = { };
	STARTUPINFOW startupInfo = { };
	startupInfo.cb = sizeof(STARTUPINFOW);
	startupInfo.wShowWindow = (WORD)showCmd;
	startupInfo.dwFlags = STARTF_USESHOWWINDOW;
	std::wstring commandLine= parameters;

	auto result = ::CreateProcessW(application,
							commandLine.data(), nullptr, nullptr, FALSE,
							NORMAL_PRIORITY_CLASS,
							nullptr, directory,
							&startupInfo, &processInfo);
	if(!result)
		return FALSE;

	// Wait until child process exits.
	if(wait && processInfo.hProcess)
		::WaitForSingleObject(processInfo.hProcess, INFINITE);

	if(processInfo.hThread)
		::CloseHandle(processInfo.hThread);
	if(processInfo.hProcess)
		::CloseHandle(processInfo.hProcess);

	return result;
}

static bool IsDirectoryExists(const std::wstring_view &path)
{
	auto attr = ::GetFileAttributesW(path.data());
	return (attr != UINT32_MAX && (attr & FILE_ATTRIBUTE_DIRECTORY));
}

// Checks if a file exists (accessible)
static bool IsFileExists(const std::wstring_view &path)
{
	auto attr = ::GetFileAttributesW(path.data());
	//return (attr != INVALID_FILE_ATTRIBUTES && (!(attr & FILE_ATTRIBUTE_DIRECTORY)));
	if(attr == INVALID_FILE_ATTRIBUTES)
	{
		auto errval = ::GetLastError();
		return (errval != ERROR_FILE_NOT_FOUND)
			&& (errval != ERROR_PATH_NOT_FOUND)
			&& (errval != ERROR_INVALID_NAME)
			&& (errval != ERROR_INVALID_DRIVE)
			&& (errval != ERROR_NOT_READY)
			&& (errval != ERROR_INVALID_PARAMETER)
			&& (errval != ERROR_BAD_PATHNAME)
			&& (errval != ERROR_BAD_NETPATH);
	}
	return true;
}
*/

static std::wstring JoinPath(const std::wstring &path1, const std::wstring &path2)
{
	std::wstring path = path1;
	if(path.size() > 0 && path.back() != L'\\')
	{
		if(path2.size() > 0 && path2.front() != L'\\')
			path += L'\\';
	}
	// path, not path1: the separator is appended to the local copy.
	return path + path2;
}

static bool InstallFolder(MSIHANDLE hInstall, std::wstring& install_folder, bool find_by_reg)
{
	MSI msi(hInstall);
	install_folder = msi.InstallFolder();

	// A deferred custom action runs in the installer's own elevated process and
	// cannot read INSTALLFOLDER - the only property it can see is the
	// CustomActionData its immediate counterpart set for it.
	if(install_folder.size() == 0)
		msi.get(L"CustomActionData", install_folder);

	if(install_folder.size() == 0 && find_by_reg)
	{
		/*
			Last resort: the folder of the registered taraseo.dll.

			Read from HKLM explicitly. HKCR is a merged view that includes
			HKCU\Software\Classes, so any user could otherwise point this
			elevated action at a folder of their choosing. The registration is
			made by the 64-bit taraseo.exe, so the 64-bit view is opened with
			KEY_WOW64_64KEY in samDesired (this DLL may be 32-bit); it used to
			be OR'ed into RegGetValue's dwFlags, where it is not a valid flag.
			On failure install_folder stays empty, rather than MAX_PATH NULs
			that the size() check below took for a path.
		*/
		HKEY key = nullptr;
		if(ERROR_SUCCESS == ::RegOpenKeyExW(HKEY_LOCAL_MACHINE,
											L"SOFTWARE\\Classes\\CLSID\\{BAE3934B-8A6A-4BFB-81BD-3FC599A1BAF1}\\InprocServer32",
											0, KEY_QUERY_VALUE | KEY_WOW64_64KEY, &key))
		{
			wchar_t module[MAX_PATH]{};
			DWORD bytes = sizeof(module);	// RegGetValue takes a size in bytes
			auto rc = ::RegGetValueW(key, nullptr, nullptr, RRF_RT_REG_SZ, nullptr, module, &bytes);
			::RegCloseKey(key);

			if(rc == ERROR_SUCCESS)
			{
				std::wstring path = module;
				auto p = path.find_last_of(L'\\');
				if(p != path.npos)
					install_folder = path.substr(0, p + 1);
			}
		}
	}
	return install_folder.size() > 0;
}
/*
bool start(MSIHANDLE hInstall, const wchar_t *parameters, bool run_as_admin, bool wait, bool find_dir_by_reg)
{
	auto result = false;
	MSI msi(hInstall);
	std::wstring install_folder;
	if(InstallFolder(hInstall, install_folder, find_dir_by_reg))
	{
		std::wstring sh = std::move(JoinPath(install_folder, FILEEXE));
		result = ShellExec(JoinPath(install_folder, FILEEXE).c_str(), 
							parameters, install_folder.c_str(), true, SW_HIDE, true);
		std::wstring old = std::move(JoinPath(install_folder, FILEOLD));
		if(::PathFileExistsW(old.c_str()))
			::DeleteFileW(old.c_str());
	}
	return result;
}
*/
//MsiGetProperty (hMSI, "CustomActionData", strOurVersion, numSize);
//::MsiSetPropertyW(hInstall, L"MSIRESTARTMANAGERCONTROL", L"Disable");

//constexpr auto UninstallKey = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\";

/*
	taraseo.nss is the user's file, and a major upgrade destroyed it.

	CONFIG used to be NeverOverwrite. Whether a component installs at all is
	resolved during costing, while the old product's taraseo.nss is still on disk,
	so the new product resolved CONFIG to "install nothing" - and the removal of
	the old product (RemoveExistingProducts) then took the file with it, since
	nothing else held the component any more. Upgrade log of that authoring:

		Component: CONFIG; Installed: Absent; Request: Local;  Action: Null
		Component: CONFIG; Installed: Local;  Request: Absent; Action: Absent
		Executing op: FileRemove(,FileName=taraseo.nss,,)

	NeverOverwrite is dropped in setup.wxs, so the new product owns CONFIG and
	the removal no longer deletes it. Without NeverOverwrite the stock file may
	replace the user's one (Windows Installer only keeps an unversioned file
	whose Modified date is later than its Create date, which a config restored
	by a backup tool does not satisfy), so the file is also copied out by the
	immediate Update action and copied back after InstallFiles by the deferred
	RestoreConfig action.

	The backup lives under %ProgramData%, whose default ACL grants
	BUILTIN\Users (CI)(WD,AD), because the immediate action runs as the
	invoking user. The version's own config is written beside the restored one
	as taraseo.nss.stock-new when the two differ, rather than being lost.

	The copy is not deleted once restored: if the transaction rolls back after
	the restore, file-level rollback takes the restored config with it and this
	copy is the only one left. It is overwritten by the next upgrade that finds
	a config, and removed on a real uninstall.

		https://learn.microsoft.com/en-us/windows/win32/msi/component-table
		https://learn.microsoft.com/en-us/windows/win32/msi/file-versioning-rules
		https://learn.microsoft.com/en-us/windows/win32/msi/deferred-execution-custom-actions
*/
static std::wstring ProgramDataFolder()
{
	wchar_t root[MAX_PATH]{};
	auto length = ::ExpandEnvironmentStringsW(L"%ProgramData%", root, ARRAYSIZE(root));

	// The return is a character count including the terminator, and zero on
	// failure; anything larger than the buffer means it was truncated.
	if(length == 0 || length > ARRAYSIZE(root))
		return {};

	return root;
}

static std::wstring ConfigBackupPath()
{
	auto root = ProgramDataFolder();
	if(root.empty())
		return {};

	return JoinPath(JoinPath(JoinPath(root, L"Taraseo"), L"Shell"), FILECONFIGBACKUP);
}

static bool BackupUserConfig(const std::wstring &install_folder)
{
	auto config = JoinPath(install_folder, FILECONFIG);

	// Nothing to save.
	if(!::PathFileExistsW(config.c_str()))
		return false;

	auto root = ProgramDataFolder();
	if(root.empty())
		return false;

	// Two levels, and CreateDirectory on one that already exists is harmless.
	auto vendor = JoinPath(root, L"Taraseo");
	auto folder = JoinPath(vendor, L"Shell");
	::CreateDirectoryW(vendor.c_str(), nullptr);
	::CreateDirectoryW(folder.c_str(), nullptr);

	return ::CopyFileW(config.c_str(), JoinPath(folder, FILECONFIGBACKUP).c_str(), FALSE) != FALSE;
}

// Byte-for-byte, so a config that only moved is not reported as changed.
static bool SameContent(const std::wstring &a, const std::wstring &b)
{
	WIN32_FILE_ATTRIBUTE_DATA fa{}, fb{};
	if(!::GetFileAttributesExW(a.c_str(), GetFileExInfoStandard, &fa)
	   || !::GetFileAttributesExW(b.c_str(), GetFileExInfoStandard, &fb))
		return false;

	if(fa.nFileSizeHigh != fb.nFileSizeHigh || fa.nFileSizeLow != fb.nFileSizeLow)
		return false;

	auto open = [](const std::wstring &path)
	{
		return ::CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
							 OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
	};

	auto ha = open(a);
	auto hb = open(b);

	auto same = (ha != INVALID_HANDLE_VALUE && hb != INVALID_HANDLE_VALUE);
	while(same)
	{
		char ba[4096], bb[4096];
		DWORD ra = 0, rb = 0;
		if(!::ReadFile(ha, ba, sizeof(ba), &ra, nullptr)
		   || !::ReadFile(hb, bb, sizeof(bb), &rb, nullptr))
		{
			same = false;
			break;
		}
		if(ra != rb || ::memcmp(ba, bb, ra) != 0)
		{
			same = false;
			break;
		}
		if(ra == 0)
			break;
	}

	if(ha != INVALID_HANDLE_VALUE) ::CloseHandle(ha);
	if(hb != INVALID_HANDLE_VALUE) ::CloseHandle(hb);
	return same;
}

static void RestoreUserConfig(const std::wstring &install_folder)
{
	auto backup = ConfigBackupPath();
	if(backup.empty() || !::PathFileExistsW(backup.c_str()))
		return;

	auto config = JoinPath(install_folder, FILECONFIG);

	// Tras cada actualización se conserva por defecto el taraseo.nss nuevo del
	// paquete; si el anterior era distinto se guarda al lado como taraseo.nss.backup
	// para no perder cambios manuales sin impedir que se aplique la versión nueva.
	if(::PathFileExistsW(config.c_str()) && !SameContent(config, backup))
		::CopyFileW(backup.c_str(), JoinPath(install_folder, L"taraseo.nss.backup").c_str(), FALSE);
}

static std::wstring ExpandEnvFolder(const wchar_t *expr)
{
	wchar_t buf[MAX_PATH * 2]{};
	auto length = ::ExpandEnvironmentStringsW(expr, buf, ARRAYSIZE(buf));
	if(length == 0 || length > ARRAYSIZE(buf))
		return {};
	if(buf[0] == L'%')
		return {};
	return buf;
}

static void DeleteTreeSafe(const std::wstring &dir)
{
	if(dir.empty())
		return;
	DWORD attr = ::GetFileAttributesW(dir.c_str());
	if(attr == INVALID_FILE_ATTRIBUTES)
		return;
	if(!(attr & FILE_ATTRIBUTE_DIRECTORY))
	{
		if(attr & FILE_ATTRIBUTE_READONLY)
			::SetFileAttributesW(dir.c_str(), attr & ~FILE_ATTRIBUTE_READONLY);
		::DeleteFileW(dir.c_str());
		return;
	}
	if(attr & FILE_ATTRIBUTE_REPARSE_POINT)
	{
		::RemoveDirectoryW(dir.c_str());
		return;
	}

	WIN32_FIND_DATAW fd{};
	HANDLE find = ::FindFirstFileW(JoinPath(dir, L"*").c_str(), &fd);
	if(find != INVALID_HANDLE_VALUE)
	{
		do
		{
			if(::wcscmp(fd.cFileName, L".") == 0 || ::wcscmp(fd.cFileName, L"..") == 0)
				continue;
			std::wstring child = JoinPath(dir, fd.cFileName);
			if(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
			{
				DeleteTreeSafe(child);
			}
			else
			{
				if(fd.dwFileAttributes & FILE_ATTRIBUTE_READONLY)
					::SetFileAttributesW(child.c_str(), fd.dwFileAttributes & ~FILE_ATTRIBUTE_READONLY);
				::DeleteFileW(child.c_str());
			}
		}
		while(::FindNextFileW(find, &fd));
		::FindClose(find);
	}

	if(attr & FILE_ATTRIBUTE_READONLY)
		::SetFileAttributesW(dir.c_str(), attr & ~FILE_ATTRIBUTE_READONLY);
	::RemoveDirectoryW(dir.c_str());
}

static void DeleteTempTaraseo()
{
	wchar_t temp[MAX_PATH * 2]{};
	DWORD n = ::GetTempPathW(ARRAYSIZE(temp), temp);
	if(n == 0 || n >= ARRAYSIZE(temp))
		return;

	std::wstring temp_dir(temp);
	WIN32_FIND_DATAW fd{};
	HANDLE find = ::FindFirstFileW(JoinPath(temp_dir, L"Taraseo*").c_str(), &fd);
	if(find == INVALID_HANDLE_VALUE)
		return;

	do
	{
		if(::wcscmp(fd.cFileName, L".") == 0 || ::wcscmp(fd.cFileName, L"..") == 0)
			continue;
		DeleteTreeSafe(JoinPath(temp_dir, fd.cFileName));
	}
	while(::FindNextFileW(find, &fd));
	::FindClose(find);
}

static void DeleteRegTree(HKEY root, const wchar_t *subkey, REGSAM view)
{
	HKEY key = nullptr;
	if(ERROR_SUCCESS == ::RegOpenKeyExW(root, subkey, 0,
										DELETE | KEY_ENUMERATE_SUB_KEYS | KEY_QUERY_VALUE | KEY_SET_VALUE | view,
										&key))
	{
		::RegDeleteTreeW(key, nullptr);
		::RegCloseKey(key);
		::RegDeleteKeyExW(root, subkey, view, 0);
	}
}

static void PurgeUserTraces()
{
	// Entrada de inicio automático del usuario actual
	::RegDeleteKeyValueW(HKEY_CURRENT_USER, APPRUNKEY, APPRUNVALUE);

	// Claves de registro del usuario actual
	DeleteRegTree(HKEY_CURRENT_USER, L"Software\\Taraseo", KEY_WOW64_64KEY);
	DeleteRegTree(HKEY_CURRENT_USER, L"Software\\Taraseo", KEY_WOW64_32KEY);

	// Carpetas de configuración, respaldos, caché, logs y temporales del usuario
	auto appdata = ExpandEnvFolder(L"%APPDATA%");
	if(!appdata.empty())
		DeleteTreeSafe(JoinPath(appdata, L"Taraseo"));

	auto localappdata = ExpandEnvFolder(L"%LOCALAPPDATA%");
	if(!localappdata.empty())
		DeleteTreeSafe(JoinPath(localappdata, L"Taraseo"));

	DeleteTempTaraseo();
}

static void DiscardUserConfigBackup()
{
	auto backup = ConfigBackupPath();
	if(backup.empty())
		return;

	::DeleteFileW(backup.c_str());

	// Both refuse when the directory is not empty, which is the wanted answer.
	auto root = ProgramDataFolder();
	if(!root.empty())
	{
		auto vendor = JoinPath(root, L"Taraseo");
		::RemoveDirectoryW(JoinPath(vendor, L"Shell").c_str());
		::RemoveDirectoryW(vendor.c_str());
	}
}

/*
	Frees the canonical taraseo.dll path so Windows Installer can write the new
	binary instead of demanding a reboot.

	Windows will not let a mapped image be overwritten or deleted, but it will
	let it be renamed within its volume - and taraseo.dll is mapped into every
	process that has raised a shell context menu.

	This used to rotate to a fixed "shell.old", which worked exactly once. After
	that the name was taken by a rotation that was itself still mapped, so
	MoveFileW refused to overwrite it and the DeleteFileW that followed could not
	remove a mapped file either - and neither result was checked.
*/
static bool RotateOutOfTheWay(const std::wstring &path)
{
	if(!::PathFileExistsW(path.c_str()))
		return true;

	SYSTEMTIME st{};
	::GetLocalTime(&st);

	// A name that cannot already be taken, however many times this has run.
	// No MOVEFILE_REPLACE_EXISTING: a name that is already there belongs to an
	// earlier rotation that something may still have mapped.
	for(int attempt = 0; attempt < 64; attempt++)
	{
		wchar_t suffix[96]{};
		::swprintf(suffix, ARRAYSIZE(suffix), L".old.%04u%02u%02u%02u%02u%02u_%lu_%d",
				   st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond,
				   ::GetCurrentProcessId(), attempt);

		std::wstring rotated = path + suffix;
		if(::PathFileExistsW(rotated.c_str()))
			continue;

		if(::MoveFileExW(path.c_str(), rotated.c_str(), 0))
			return true;
	}

	return false;
}

// Rotations left by earlier installs, once nothing maps them any more. Deleting
// one that is still mapped fails harmlessly and it is tried again next time.
static void PruneRotations(const std::wstring &install_folder)
{
	const wchar_t *patterns[] = { L"taraseo.dll.old*", L"taraseo.x86.dll.old*", L"taraseo.exe.old*", FILEOLD };

	for(auto pattern : patterns)
	{
		WIN32_FIND_DATAW fd{};
		auto find = ::FindFirstFileW(JoinPath(install_folder, pattern).c_str(), &fd);
		if(find == INVALID_HANDLE_VALUE)
			continue;

		do
		{
			if(!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
				::DeleteFileW(JoinPath(install_folder, fd.cFileName).c_str());
		}
		while(::FindNextFileW(find, &fd));

		::FindClose(find);
	}
}

UINT __stdcall Install(MSIHANDLE hInstall)
{
	std::wstring install_folder;
	if(InstallFolder(hInstall, install_folder, false))
	{
		// Actualizar automáticamente la configuración personal del usuario (%APPDATA%\Taraseo)
		// a la versión nueva tras instalar o actualizar (creando antes respaldo en backups\).
		ShellExec(JoinPath(install_folder, FILEEXE).c_str(),
				  L"-config:upgrade -take:all", install_folder.c_str(), false, SW_HIDE, true);

		ShellExec(JoinPath(install_folder, FILEEXE).c_str(),
				  L"-r -s -t -restart", install_folder.c_str(), true, SW_HIDE, true);

		// Explorer has just been restarted, so the rotation this install made
		// may already be unmapped.
		PruneRotations(install_folder);

		// Update closed the app in the tray: it goes back there.
		std::wstring closed;
		if(MSI(hInstall).get(PROPAPPCLOSED, closed) && closed.c_str()[0] == L'1')
			ShellExec(JoinPath(install_folder, APPEXE).c_str(), L"--background", install_folder.c_str(), false, SW_HIDE, false);
	}
	return ERROR_SUCCESS;
	//return ERROR_INSTALL_FAILURE;
}

UINT __stdcall Uninstall(MSIHANDLE hInstall)
{
	MSI msi(hInstall);
	std::wstring purge;
	bool purge_all = msi.get(L"TARASEO_PURGE_ALL", purge) && !purge.empty() && purge[0] == L'1';

	// Al desinstalar desde Configuración de Windows (Aplicaciones instaladas), Windows
	// ejecuta msiexec en modo básico (/qb, UILevel=3) y omite la interfaz del asistente
	// donde está la casilla. En ese caso preguntamos aquí al usuario (nunca en /qn silencioso).
	if(!purge_all)
	{
		std::wstring ui_level_str;
		int ui_level = 0;
		if(msi.get(L"UILevel", ui_level_str) && !ui_level_str.empty())
			ui_level = ::_wtoi(ui_level_str.c_str());

		if(ui_level == 3 || ui_level == 4)
		{
			const wchar_t *msg =
				L"¿Deseas eliminar también todo rastro de Taraseo en este equipo?\n\n"
				L"Esto incluye tu configuración personal (%APPDATA%\\Taraseo), respaldos, "
				L"archivos temporales, caché y claves del registro.\n\n"
				L"• Sí: desinstalar y eliminar todo rastro de Taraseo.\n"
				L"• No: desinstalar conservando tu configuración personal.\n"
				L"• Cancelar: cancelar la desinstalación.";
			int choice = ::MessageBoxW(
				::GetForegroundWindow(),
				msg,
				L"Desinstalar Taraseo",
				MB_YESNOCANCEL | MB_ICONQUESTION | MB_DEFBUTTON2 | MB_SETFOREGROUND);
			if(choice == IDCANCEL)
				return ERROR_INSTALL_USEREXIT;
			if(choice == IDYES)
			{
				purge_all = true;
				msi.set(L"TARASEO_PURGE_ALL", L"1");
			}
		}
	}

	// The app in the tray goes first, so its exe can be removed, and Windows no
	// longer starts it at sign-in (for the user who uninstalls; another user's
	// Run entry points to a missing file and Windows skips it).
	CloseRunningApp();

	std::wstring install_folder;
	if(InstallFolder(hInstall, install_folder, true))
	{
		RemoveRunEntry(install_folder);
		if(purge_all)
		{
			ShellExec(JoinPath(install_folder, FILEEXE).c_str(),
					  L"-u -user -s -t", install_folder.c_str(), false, SW_HIDE, true);
		}
		ShellExec(JoinPath(install_folder, FILEEXE).c_str(),
				  L"-u -s -t -restart", install_folder.c_str(), true, SW_HIDE, true);
	}

	// A real uninstall, not the removal half of an upgrade - the condition on
	// this action in InstallExecuteSequence excludes UPGRADINGPRODUCTCODE. So
	// nothing is going to ask for the saved config again.
	DiscardUserConfigBackup();

	if(purge_all)
		PurgeUserTraces();

	return ERROR_SUCCESS;
	//return res ? ERROR_SUCCESS : ERROR_INSTALL_FAILURE;
}

// Deferred y elevado (después de RemoveFiles): elimina rastros de equipo cuando
// el usuario marcó la opción de limpieza total (TARASEO_PURGE_ALL = 1).
UINT __stdcall PurgeMachine(MSIHANDLE hInstall)
{
	DeleteRegTree(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Taraseo", KEY_WOW64_64KEY);
	DeleteRegTree(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Taraseo", KEY_WOW64_32KEY);

	auto progdata = ProgramDataFolder();
	if(!progdata.empty())
		DeleteTreeSafe(JoinPath(progdata, L"Taraseo"));

	std::wstring install_folder;
	if(InstallFolder(hInstall, install_folder, false))
	{
		PruneRotations(install_folder);
		DeleteTreeSafe(install_folder);
	}

	return ERROR_SUCCESS;
}

UINT __stdcall Update(MSIHANDLE hInstall)
{
	std::wstring install_folder;
	if(InstallFolder(hInstall, install_folder, true))
	{
		// This entry point is scheduled twice - immediate and deferred, see
		// setup.wxs. Only the immediate one saves the config:
		// MSIRUNMODE_SCHEDULED is true for "a custom action called from install
		// script execution", i.e. the deferred half, which runs as LocalSystem;
		// letting it create the backup directory would leave Users read-only on
		// it, and every later upgrade's immediate half could not write there.
		//
		//   https://learn.microsoft.com/en-us/windows/win32/api/msiquery/nf-msiquery-msigetmode
		if(!::MsiGetMode(hInstall, MSIRUNMODE_SCHEDULED))
		{
			if(BackupUserConfig(install_folder))
				MSI(hInstall).set(PROPCONFIGSAVED, L"1");

			// Before InstallValidate looks for files in use: the app in the tray
			// lets go of TaraseoApp.exe; Install starts it again.
			if(CloseRunningApp())
				MSI(hInstall).set(PROPAPPCLOSED, L"1");
		}

		RotateOutOfTheWay(JoinPath(install_folder, FILEDLL));
		RotateOutOfTheWay(JoinPath(install_folder, FILEDLL32));
		PruneRotations(install_folder);
	}
	return ERROR_SUCCESS;
}

// Deferred, after InstallFiles: the package's own files are on disk by now, so
// this is the point at which the saved config can be put back over them.
UINT __stdcall RestoreConfig(MSIHANDLE hInstall)
{
	std::wstring install_folder;
	if(InstallFolder(hInstall, install_folder, true))
		RestoreUserConfig(install_folder);

	return ERROR_SUCCESS;
}

static std::wstring NormalizeDir(std::wstring path)
{
	while(!path.empty() && (path.back() == L'\\' || path.back() == L'/'))
		path.pop_back();
	return path;
}

static bool SameDir(const std::wstring &a, const std::wstring &b)
{
	auto na = NormalizeDir(a);
	auto nb = NormalizeDir(b);
	return !na.empty() && na.size() == nb.size() && ::_wcsicmp(na.c_str(), nb.c_str()) == 0;
}

static std::wstring QueryMsiProductProp(const wchar_t *product_code, const wchar_t *prop)
{
	DWORD len = 0;
	if(ERROR_SUCCESS != ::MsiGetProductInfoW(product_code, prop, nullptr, &len) || len == 0)
		return {};
	std::wstring value(len + 1, L'\0');
	DWORD size = len + 1;
	if(ERROR_SUCCESS != ::MsiGetProductInfoW(product_code, prop, value.data(), &size))
		return {};
	value.resize(size);
	return value;
}

static bool ReadRegistryString(HKEY root, const wchar_t *subkey, std::wstring &out)
{
	DWORD size = 0;
	constexpr DWORD flags = RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_SUBKEY_WOW6464KEY;
	if(ERROR_SUCCESS != ::RegGetValueW(root, subkey, nullptr, flags, nullptr, nullptr, &size) || size < sizeof(wchar_t))
		return false;
	std::wstring raw(size / sizeof(wchar_t) + 1, L'\0');
	size = static_cast<DWORD>(raw.size() * sizeof(wchar_t));
	if(ERROR_SUCCESS != ::RegGetValueW(root, subkey, nullptr, flags, nullptr, raw.data(), &size))
		return false;
	raw.resize(::wcsnlen(raw.c_str(), raw.size()));
	if(raw.empty())
		return false;
	std::wstring expanded(MAX_PATH * 2, L'\0');
	DWORD n = ::ExpandEnvironmentStringsW(raw.c_str(), expanded.data(), static_cast<DWORD>(expanded.size()));
	if(n > 0 && n <= expanded.size())
	{
		expanded.resize(n - 1);
		out = std::move(expanded);
	}
	else
	{
		out = std::move(raw);
	}
	return !out.empty();
}

/*
	Detecta instalaciones previas de Shell, Shell Pro o Taraseo (por MSI o registro
	manual/portable) durante InstallUISequence, pregunta al usuario si desea
	desinstalarlas y ejecuta la desinstalación antes de continuar.
*/
extern "C" UINT __stdcall CheckPreviousInstalls(MSIHANDLE hInstall)
{
	MSI msi(hInstall);

	// Solo preguntar en instalaciones interactivas (no en /qn silenciosas).
	std::wstring ui_level;
	if(msi.get(L"UILevel", ui_level) && !ui_level.empty())
	{
		if(::_wtoi(ui_level.c_str()) < 4)
			return ERROR_SUCCESS;
	}

	const std::wstring current_product = msi.ProductCode();

	struct MsiInstall
	{
		std::wstring code;
		std::wstring name;
		std::wstring version;
		std::wstring dir;
	};
	struct ManualInstall
	{
		std::wstring dir;
		std::wstring exe;
	};

	std::vector<MsiInstall> msi_installs;
	std::vector<ManualInstall> manual_installs;

	// Solo detectar instalaciones previas de Shell / Shell Pro (legacy).
	// Las instalaciones MSI previas de Taraseo se actualizan directamente en su lugar
	// mediante la actualización mayor nativa de Windows Installer (UPGRADEFOUND).
	bool has_taraseo_msi = false;
	{
		wchar_t product_code[39]{};
		if(ERROR_SUCCESS == ::MsiEnumRelatedProductsW(UPGRADECODE_TARASEO, 0, 0, product_code))
			has_taraseo_msi = true;
	}

	const wchar_t *upgrade_codes[] = { UPGRADECODE_LEGACY };
	for(const wchar_t *upgrade_code : upgrade_codes)
	{
		wchar_t product_code[39]{};
		for(DWORD idx = 0; ERROR_SUCCESS == ::MsiEnumRelatedProductsW(upgrade_code, 0, idx, product_code); ++idx)
		{
			if(!current_product.empty() && ::_wcsicmp(product_code, current_product.c_str()) == 0)
				continue;

			bool duplicate = false;
			for(const auto &existing : msi_installs)
			{
				if(::_wcsicmp(existing.code.c_str(), product_code) == 0)
				{
					duplicate = true;
					break;
				}
			}
			if(duplicate)
				continue;

			MsiInstall item;
			item.code = product_code;
			item.name = QueryMsiProductProp(product_code, INSTALLPROPERTY_PRODUCTNAME);
			if(item.name.empty())
				item.name = L"Instalación anterior";
			item.version = QueryMsiProductProp(product_code, INSTALLPROPERTY_VERSIONSTRING);
			item.dir = QueryMsiProductProp(product_code, INSTALLPROPERTY_INSTALLLOCATION);
			msi_installs.push_back(std::move(item));
		}
	}

	// Detectar instalaciones portables o manuales registradas por CLSID (excluyendo
	// la instalación MSI de Taraseo, que se actualiza en su lugar sin aviso de conflicto).
	const HKEY roots[] = { HKEY_LOCAL_MACHINE, HKEY_CURRENT_USER };
	for(HKEY root : roots)
	{
		std::wstring dll_path;
		if(!ReadRegistryString(root, CLSID_INPROC_KEY, dll_path))
			continue;
		auto slash = dll_path.find_last_of(L"\\/");
		if(slash == std::wstring::npos)
			continue;
		std::wstring dir = dll_path.substr(0, slash);

		bool covered = false;
		for(const auto &m : msi_installs)
		{
			if(SameDir(m.dir, dir))
			{
				covered = true;
				break;
			}
		}
		if(!covered)
		{
			for(const auto &man : manual_installs)
			{
				if(SameDir(man.dir, dir))
				{
					covered = true;
					break;
				}
			}
		}
		if(covered)
			continue;

		std::wstring exe = dir + L"\\taraseo.exe";
		if(::PathFileExistsW(exe.c_str()))
		{
			// Si ya existe un MSI de Taraseo instalado, este registro pertenece a esa
			// instalación y el propio MSI lo actualizará directamente.
			if(has_taraseo_msi)
				continue;
		}
		else
		{
			exe = dir + L"\\shell.exe";
			if(!::PathFileExistsW(exe.c_str()))
				continue;
		}
		manual_installs.push_back({ std::move(dir), std::move(exe) });
	}

	if(msi_installs.empty() && manual_installs.empty())
		return ERROR_SUCCESS;

	std::wstring message = L"Se detectaron las siguientes instalaciones previas en este equipo:\n\n";
	for(const auto &m : msi_installs)
	{
		message += L"• ";
		message += m.name;
		if(!m.version.empty())
		{
			message += L" ";
			message += m.version;
		}
		message += L" (instalador MSI)\n";
	}
	for(const auto &man : manual_installs)
	{
		message += L"• Instalación manual o portable en ";
		message += man.dir;
		message += L"\n";
	}
	message += L"\nMantener otra instalación registrada puede causar conflictos en el menú contextual.\n\n";
	message += L"¿Deseas desinstalar las instalaciones anteriores antes de continuar?\n\n";
	message += L"• Sí: desinstalar las versiones anteriores y continuar.\n";
	message += L"• No: continuar sin desinstalar.\n";
	message += L"• Cancelar: salir del instalador.";

	int choice = ::MessageBoxW(
		::GetForegroundWindow(),
		message.c_str(),
		L"Taraseo",
		MB_YESNOCANCEL | MB_ICONQUESTION | MB_DEFBUTTON1 | MB_SETFOREGROUND);

	if(choice == IDCANCEL)
		return ERROR_INSTALL_USEREXIT;

	if(choice == IDYES)
	{
		CloseWindowByClass(LEGACYAPPWINDOWCLASS);
		CloseWindowByClass(APPWINDOWCLASS);

		for(const auto &m : msi_installs)
		{
			std::wstring params = L"/x " + m.code + L" /passive /norestart";
			ShellExec(L"msiexec.exe", params.c_str(), nullptr, false, SW_SHOWNORMAL, true);
		}
		for(const auto &man : manual_installs)
		{
			ShellExec(man.exe.c_str(), L"-u -s -t", man.dir.c_str(), true, SW_HIDE, true);
		}
	}

	return ERROR_SUCCESS;
}

extern "C" BOOL WINAPI DllMain(IN HINSTANCE hInst, IN ULONG ulReason, IN LPVOID)
{
	switch(ulReason)
	{
		case DLL_PROCESS_ATTACH:
			break;

		case DLL_PROCESS_DETACH:
			break;
	}

	return TRUE;
}


