@echo off

echo build setup...
echo.

cd wix
set arch=%~1
set bin=..\..\bin
set out=..\..\..\packages

if "%~1" == "x86" (
	set arch=x86
) else if "%~1" == "arm64" (
	set arch=arm64
) else (
	set arch=x64
)

echo %arch%

if not exist %out% mkdir %out%
if exist %out%\Taraseo-1.0.1-%arch%.msi del %out%\Taraseo-1.0.1-%arch%.msi

echo WIX

set extra=
if exist %out%\TaraseoApp.exe (
	set extra=%extra% -d AppExe=%out%\TaraseoApp.exe
) else if exist %bin%\TaraseoApp.exe (
	set extra=%extra% -d AppExe=%bin%\TaraseoApp.exe
)
if /i "%arch%" == "x64" if exist %bin%\taraseo.x86.dll set extra=%extra% -d X86Dll=%bin%\taraseo.x86.dll

wix.exe --version
echo.
wix.exe build -o %out%\Taraseo-1.0.1-%arch%.msi setup.wxs -arch %arch% %extra%

if exist %out%\Taraseo-1.0.1-%arch%.wixpdb del %out%\Taraseo-1.0.1-%arch%.wixpdb>nul
echo.
pause