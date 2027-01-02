#pragma once

#include <VersionHelpers.h>

namespace Taraseo
{
	namespace IO
	{
		enum class PathType : int
		{
			Unknown = -1,
			Namespace,
			File,
			Desktop,
			Directory,
			Drive,
			Fixed,
			Removable,
			Floppy,
			DVD,
			VHD,
			USB,
			Remote,
			Taskbar,
			Back,
			Back_Namespace,
			Back_Directory,
			Back_Drive,
			Back_Fixed,
			Back_Removable,
			Back_DVD,
			Back_VHD,
			Back_USB,
			Back_Remote,
			Computer,
			Recyclebin
		};

		class SmartFileMapping
		{
		public:
			SmartFileMapping(void* v) { m_v = v; }
			~SmartFileMapping(void) { if(m_v) ::UnmapViewOfFile(m_v); }
			operator LPVOID(void) { return m_v; }
		private:
			void* m_v = nullptr;
		};

		// File properties
		class FileProperties
		{
		public:
			string	Path;
			string	PathRaw;

			BOOL	FileSystem = FALSE;
			BOOL	FileSysAnceStor = FALSE;
			BOOL	Folder = FALSE;
			BOOL	Namespace = FALSE;
			BOOL	File = FALSE;
			BOOL	Dir = FALSE;
			BOOL	Removable = FALSE;
			BOOL	Link = FALSE;
			BOOL	Stream = FALSE;
			BOOL	DropTarget = FALSE;
			BOOL	HasStorage = FALSE;
			BOOL	CanMoniker = FALSE;
			BOOL	IsFile = FALSE;
			BOOL	IsDir = FALSE;
			BOOL	IsNamespace = FALSE;
			BOOL	Background = FALSE;
			BOOL	ReadOnly = FALSE;
			BOOL	Hidden = FALSE;
			SFGAOF	Attr = 0;

			FileProperties() noexcept
			{
			}
		};

		static inline PathType GetPathType(PathType pathType)
		{
			switch(pathType)
			{
				case PathType::Desktop:
					return PathType::Desktop;

				case PathType::Namespace:
					return PathType::Namespace;

				case PathType::Drive:
				case PathType::Fixed:
				case PathType::VHD:
				case PathType::DVD:
				case PathType::Floppy:
				case PathType::USB:
				case PathType::Removable:
					return PathType::Drive;

				case PathType::Directory:
					return PathType::Directory;

				case PathType::File:
					return PathType::File;
				
				case PathType::Remote:
					return PathType::Remote;

				default:
					return PathType::Unknown;
			}
		}

		struct DriveQueryCacheEntry
		{
			uint64_t stamp = 0;
			UINT driveType = DRIVE_UNKNOWN;
			int busType = BusTypeUnknown;
			bool hasDriveType = false;
			bool hasBusType = false;
		};

		static inline SRWLOCK &DriveQueryCacheLock() noexcept
		{
			static SRWLOCK lock = SRWLOCK_INIT;
			return lock;
		}

		static inline DriveQueryCacheEntry *DriveQueryCache() noexcept
		{
			static DriveQueryCacheEntry entries[26]{};
			return entries;
		}

		static inline int DriveLetterIndex(const wchar_t *path) noexcept
		{
			if(!path || !path[0])
				return -1;
			wchar_t ch = path[0];
			if(ch >= L'a' && ch <= L'z')
				return static_cast<int>(ch - L'a');
			if(ch >= L'A' && ch <= L'Z')
				return static_cast<int>(ch - L'A');
			return -1;
		}

		static inline UINT GetDriveTypeCached(const wchar_t *pPath, DWORD timeoutMs = 1500, bool *timedOut = nullptr) noexcept
		{
			if(timedOut)
				*timedOut = false;
			if(!pPath || !pPath[0])
				return DRIVE_UNKNOWN;

			constexpr uint64_t CacheTtlMs = 30000;
			int idx = DriveLetterIndex(pPath);
			uint64_t now = ::GetTickCount64();

			if(idx >= 0)
			{
				::AcquireSRWLockShared(&DriveQueryCacheLock());
				auto entry = DriveQueryCache()[idx];
				::ReleaseSRWLockShared(&DriveQueryCacheLock());
				if(entry.hasDriveType && (now - entry.stamp) < CacheTtlMs)
					return entry.driveType;
			}

			struct QueryCtx
			{
				wchar_t root[4]{};
				UINT result = DRIVE_UNKNOWN;
				HANDLE done = nullptr;
				LONG refs = 2;
				void release() noexcept
				{
					if(::InterlockedDecrement(&refs) == 0)
					{
						if(done)
							::CloseHandle(done);
						delete this;
					}
				}
			};

			auto *ctx = new (std::nothrow) QueryCtx();
			if(!ctx)
				return ::GetDriveTypeW(pPath);
			ctx->root[0] = pPath[0];
			ctx->root[1] = L':';
			ctx->root[2] = L'\\';
			ctx->root[3] = L'\0';
			ctx->done = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
			if(!ctx->done)
			{
				delete ctx;
				return ::GetDriveTypeW(pPath);
			}

			HANDLE thread = ::CreateThread(nullptr, 0, [](LPVOID param) -> DWORD
			{
				auto *c = static_cast<QueryCtx *>(param);
				c->result = ::GetDriveTypeW(c->root);
				::SetEvent(c->done);
				c->release();
				return 0;
			}, ctx, 0, nullptr);

			UINT result = DRIVE_UNKNOWN;
			if(thread)
			{
				::CloseHandle(thread);
				DWORD wait = ::WaitForSingleObject(ctx->done, timeoutMs);
				if(wait == WAIT_OBJECT_0)
				{
					result = ctx->result;
				}
				else
				{
					if(timedOut)
						*timedOut = true;
					result = DRIVE_UNKNOWN;
				}
				ctx->release();
			}
			else
			{
				ctx->release();
				ctx->release();
				result = ::GetDriveTypeW(pPath);
			}

			if(idx >= 0)
			{
				::AcquireSRWLockExclusive(&DriveQueryCacheLock());
				auto &entry = DriveQueryCache()[idx];
				entry.driveType = result;
				entry.hasDriveType = true;
				entry.stamp = ::GetTickCount64();
				::ReleaseSRWLockExclusive(&DriveQueryCacheLock());
			}
			return result;
		}

		static inline int GetTypeOfDrive(const string &pPath, DWORD timeoutMs = 1500, bool *timedOut = nullptr)
		{
			if(timedOut)
				*timedOut = false;
			int busType = BusTypeUnknown;
			if(pPath.empty())
				return busType;

			constexpr uint64_t CacheTtlMs = 30000;
			int idx = DriveLetterIndex(pPath.c_str());
			uint64_t now = ::GetTickCount64();
			if(idx >= 0)
			{
				::AcquireSRWLockShared(&DriveQueryCacheLock());
				auto entry = DriveQueryCache()[idx];
				::ReleaseSRWLockShared(&DriveQueryCacheLock());
				if(entry.hasBusType && (now - entry.stamp) < CacheTtlMs)
					return entry.busType;
			}

			struct BusCtx
			{
				wchar_t devicePath[8]{};
				int result = BusTypeUnknown;
				HANDLE done = nullptr;
				LONG refs = 2;
				void release() noexcept
				{
					if(::InterlockedDecrement(&refs) == 0)
					{
						if(done)
							::CloseHandle(done);
						delete this;
					}
				}
			};

			auto *ctx = new (std::nothrow) BusCtx();
			if(!ctx)
				return busType;
			ctx->devicePath[0] = L'\\';
			ctx->devicePath[1] = L'\\';
			ctx->devicePath[2] = L'?';
			ctx->devicePath[3] = L'\\';
			ctx->devicePath[4] = pPath.c_str()[0];
			ctx->devicePath[5] = L':';
			ctx->devicePath[6] = L'\0';
			ctx->done = ::CreateEventW(nullptr, TRUE, FALSE, nullptr);
			if(!ctx->done)
			{
				delete ctx;
				return busType;
			}

			HANDLE thread = ::CreateThread(nullptr, 0, [](LPVOID param) -> DWORD
			{
				auto *c = static_cast<BusCtx *>(param);
				auto_handle device = ::CreateFileW(c->devicePath,
											GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
											nullptr, OPEN_EXISTING, 0, nullptr);
				if(device)
				{
					DWORD dwOutBytes = 0;
					STORAGE_DEVICE_DESCRIPTOR desc = {};
					STORAGE_PROPERTY_QUERY query = {};
					query.PropertyId = StorageDeviceProperty;
					query.QueryType = PropertyStandardQuery;
					if(::DeviceIoControl(device, IOCTL_STORAGE_QUERY_PROPERTY,
										 &query, sizeof(query),
										 &desc, sizeof(desc),
										 &dwOutBytes, nullptr))
					{
						c->result = desc.BusType;
					}
				}
				::SetEvent(c->done);
				c->release();
				return 0;
			}, ctx, 0, nullptr);

			if(thread)
			{
				::CloseHandle(thread);
				DWORD wait = ::WaitForSingleObject(ctx->done, timeoutMs);
				if(wait == WAIT_OBJECT_0)
				{
					busType = ctx->result;
				}
				else
				{
					if(timedOut)
						*timedOut = true;
					busType = BusTypeUnknown;
				}
				ctx->release();
			}
			else
			{
				ctx->release();
				ctx->release();
			}

			if(idx >= 0)
			{
				::AcquireSRWLockExclusive(&DriveQueryCacheLock());
				auto &entry = DriveQueryCache()[idx];
				entry.busType = busType;
				entry.hasBusType = true;
				entry.stamp = ::GetTickCount64();
				::ReleaseSRWLockExclusive(&DriveQueryCacheLock());
			}
			return busType;
		}

		static inline bool IsCOMLibrary(const wchar_t* pszFilePath)
		{
			DLL lib(pszFilePath);
			return (lib.is_func("DllRegisterServer") &&
					lib.is_func("DllUnregisterServer"));
		}

		static inline bool SetDateTime(HANDLE hFile, SYSTEMTIME *lpCreationTime, SYSTEMTIME *lpLastAccessTime, SYSTEMTIME *lpLastWriteTime)
		{
			bool result = false;
			if(hFile != INVALID_HANDLE_VALUE)
			{
				FILETIME ftCreate{};
				FILETIME ftAccess{};
				FILETIME ftWrite{};

				if(lpCreationTime)
				{
					::SystemTimeToFileTime(lpCreationTime, &ftCreate);
					::LocalFileTimeToFileTime(&ftCreate, &ftCreate);
				}

				if(lpLastAccessTime)
				{
					::SystemTimeToFileTime(lpLastAccessTime, &ftAccess);
					::LocalFileTimeToFileTime(&ftAccess, &ftAccess);
				}

				if(lpLastWriteTime)
				{
					::SystemTimeToFileTime(lpLastWriteTime, &ftWrite);
					::LocalFileTimeToFileTime(&ftWrite, &ftWrite);
				}

				result = ::SetFileTime(hFile,
									   lpCreationTime ? &ftCreate : nullptr,
									   lpLastAccessTime ? &ftAccess : nullptr,
									   lpLastWriteTime ? &ftWrite : nullptr);
			}
			return result;
		}

		static inline bool SetDateTime(const wchar_t *path, SYSTEMTIME *lpCreationTime, SYSTEMTIME *lpLastAccessTime, SYSTEMTIME *lpLastWriteTime)
		{
			bool result = false;
			auto hFile = ::CreateFileW(path, FILE_WRITE_ATTRIBUTES,
									   FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
									   nullptr, OPEN_EXISTING, 0, nullptr);
			if(hFile != INVALID_HANDLE_VALUE)
			{
				result = SetDateTime(hFile, lpCreationTime, lpLastAccessTime, lpLastWriteTime);
				::CloseHandle(hFile);
			}
			return result;
		}

		static inline bool GetDateTime(HANDLE hFile, SYSTEMTIME *lpCreationTime, SYSTEMTIME *lpLastAccessTime, SYSTEMTIME *lpLastWriteTime)
		{
			bool result = false;
			if(hFile != INVALID_HANDLE_VALUE)
			{
				FILETIME ftCreate{};
				FILETIME ftAccess{};
				FILETIME ftWrite{};
				result = ::GetFileTime(hFile, &ftCreate, &ftAccess, &ftWrite);
				if(result)
				{
					if(lpCreationTime)
					{
						::FileTimeToLocalFileTime(&ftCreate, &ftCreate);
						::FileTimeToSystemTime(&ftCreate, lpCreationTime);
					}

					if(lpLastAccessTime)
					{
						::FileTimeToLocalFileTime(&ftAccess, &ftAccess);
						::FileTimeToSystemTime(&ftAccess, lpLastAccessTime);
					}

					if(lpLastWriteTime)
					{
						::FileTimeToLocalFileTime(&ftWrite, &ftWrite);
						::FileTimeToSystemTime(&ftWrite, lpLastWriteTime);
					}
				}
			}
			return result;
		}

		static inline bool GetDateTime(const wchar_t *path, SYSTEMTIME *lpCreationTime, SYSTEMTIME *lpLastAccessTime, SYSTEMTIME *lpLastWriteTime)
		{
			bool result = false;
			auto hFile = ::CreateFileW(path, FILE_READ_ATTRIBUTES,
									   FILE_SHARE_READ | FILE_SHARE_DELETE,
									   nullptr, OPEN_EXISTING, 0, nullptr);
			if(hFile != INVALID_HANDLE_VALUE)
			{
				result = GetDateTime(hFile, lpCreationTime, lpLastAccessTime, lpLastWriteTime);
				::CloseHandle(hFile);
			}
			return result;
		}

		static inline bool DateTime(bool set, HANDLE hFile, SYSTEMTIME *lpCreationTime, SYSTEMTIME *lpLastAccessTime, SYSTEMTIME *lpLastWriteTime)
		{
			if(set)
				return SetDateTime(hFile, lpCreationTime, lpLastAccessTime, lpLastWriteTime);
			return GetDateTime(hFile, lpCreationTime, lpLastAccessTime, lpLastWriteTime);
		}

		static inline bool DateTime(bool set, const wchar_t *path, SYSTEMTIME *lpCreationTime, SYSTEMTIME *lpLastAccessTime, SYSTEMTIME *lpLastWriteTime)
		{
			if(set)
				return SetDateTime(path, lpCreationTime, lpLastAccessTime, lpLastWriteTime);
			return GetDateTime(path, lpCreationTime, lpLastAccessTime, lpLastWriteTime);
		}
	}
}
