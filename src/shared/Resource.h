#pragma once

#define VERSION_MAJOR			1
#define VERSION_MINOR			0
#define VERSION_BUILD			0
#define VERSION_REV				0
#define VERSION_YEAR			2026

#define IDI_LOGO				1100
#define IDI_IMAGES				1101
#define IDI_WORDMARK			1102

namespace Taraseo
{

#define STRINGIFY(x)			L#x
#define TOSTRING(x)				STRINGIFY(x)

#ifdef _WIN64
#define APP_PROCESS				L"64-bit"
#else
#define APP_PROCESS				L"32-bit"
#endif

//#define APP_IS_CANARY			1
//#define APP_CANARY				L"Canary"

#define APP_COMPANY				L"Taraseo"
#define APP_COMPANYLTD			APP_COMPANY L" Ltd"
#define APP_NAMEA				"Taraseo"
#define APP_NAME				L"Taraseo"
#define APP_FULLNAME			APP_NAME
//#define APP_FULLNAME_VERSION	APP_FULLNAME L" (debug)"
#define APP_FILENAME_TITLE		L"taraseo"

#define	APP_PRODUCT_VERSION		L"1.0"
#define	APP_VERSION				L"1.0.0"
//#define APP_VERSION_FULL		L"2.0 build 0"

constexpr auto APP_EMAIL		= L"";
constexpr auto APP_WEBSITE		= L"";
constexpr auto APP_WEBSITELINK	= L"";

#ifdef _WINDLL
	#define APP_FILENAME		APP_FILENAME_TITLE L".dll"
	#define TRT_MANIFEST		2
	#define TFILETYPE			VFT_DLL

	#define IDD_INPUTBOX			103
	#define IDC_INPUTBOX_PROMPT		1000
	#define IDC_INPUTBOX_EDIT		1001
	#define IDD_COMBOBOX			104
	#define IDC_COMBOBOX_PROMPT		1002
	#define IDC_COMBOBOX_COMBO		1003
	
#else
	#define APP_FILENAME		APP_FILENAME_TITLE L".exe"
	#define TRT_MANIFEST		1
	#define TFILETYPE			VFT_APP
#endif

#ifdef _DEBUG
	#define VS_DEBUG			VS_FF_DEBUG
#else
	#define VS_DEBUG			0x0L
#endif


#define IDR_CSHELL	            	101
#define IDD_DIALOG1             	102
#define IDI_RPMICON             	105
#define IDI_SHELLFONT 				106


#define IDD_CMDLINE             	1000
#define IDC_CMDLINE_TEXT			1001

#define IDS_ADMIN_PRIVILEGES		2000
#define IDS_WINDOWS_COMPATIBILITY	2001
#define IDS_REGISTER_SUCCESS		2002
#define IDS_UNREGISTER_SUCCESS		2003
#define IDS_REGISTER_NOT_SUCCESS	2004
#define IDS_UNREGISTER_NOT_SUCCESS	2005
#define IDS_RESTART_EXPLORERQ		2006
#define IDS_RESTART_EXPLORER		2007
#define IDS_SELECT_FOLDER			2008
}
