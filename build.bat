@echo off
setlocal EnableExtensions
rem Builds build\wslpm.exe. Looks first whether everything it takes is there and offers
rem to install what is missing. Nothing is downloaded or installed without a yes.

echo ==================================================
echo   wslpm - Build (C++)
echo ==================================================
echo.

rem Works from any folder and with a double click
pushd "%~dp0" || goto :failed

set "SOURCES=src\main.cpp src\app.cpp src\wsl_bridge.cpp src\operations.cpp src\theme.cpp src\i18n.cpp"
set "LOST="
for %%F in (%SOURCES% res\app.rc) do if not exist "%%F" (
    echo [MISSING] %%F
    set "LOST=1"
)
if defined LOST (
    echo [ERROR] The source code is not complete.
    echo         If it came as a ZIP archive, extract all of it and run build.bat from there.
    goto :failed
)
echo [OK] Source code

set "PATH=%PATH%;%ProgramFiles(x86)%\Microsoft Visual Studio\Installer"
set "TRIED="

:check
set "VS_PATH="
for /f "delims=" %%I in ('vswhere -latest -version 16.0 -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath 2^>nul') do set "VS_PATH=%%I"
if not defined VS_PATH (
    echo [MISSING] C++ compiler: Visual Studio or its Build Tools, 2019 or newer
    goto :install
)
call "%VS_PATH%\VC\Auxiliary\Build\vcvarsall.bat" x64 >nul 2>nul
where cl >nul 2>nul || (
    echo [MISSING] C++ compiler for x64 in "%VS_PATH%"
    goto :install
)
echo [OK] C++ compiler: "%VS_PATH%"
where rc >nul 2>nul || (
    echo [MISSING] Windows SDK
    goto :install
)
if not exist "%WindowsSdkDir%Include\%WindowsSDKVersion%um\windows.h" (
    echo [MISSING] Windows SDK headers
    goto :install
)
echo [OK] Windows SDK %WindowsSDKVersion:\=%

if not exist build mkdir build || goto :failed
rem Without the old one, a failed build cannot be taken for a new program
del /q build\wslpm.exe 2>nul
if exist build\wslpm.exe (
    echo [ERROR] build\wslpm.exe is in use. Close the program and run build.bat again.
    goto :failed
)

echo.
echo Building...
rc /nologo /fo build\app.res res\app.rc || goto :failed
cl /nologo /std:c++17 /utf-8 /EHsc /O2 /W3 /DUNICODE /D_UNICODE /I src /Fo:build\ %SOURCES% build\app.res /Fe:build\wslpm.exe /link /SUBSYSTEM:WINDOWS /MANIFEST:NO /DEPENDENTLOADFLAG:0x800 user32.lib gdi32.lib shell32.lib dwmapi.lib comctl32.lib uxtheme.lib crypt32.lib comdlg32.lib advapi32.lib cfgmgr32.lib || goto :failed

echo.
echo ==================================================
echo   BUILD SUCCESSFUL!
echo   Executable: build\wslpm.exe
echo ==================================================
echo.
popd
pause
exit /b 0

:install
if defined TRIED (
    echo [ERROR] It is still missing. The installation was not finished, or Windows has to be restarted first.
    goto :manual
)
set "TRIED=1"
set "VS_ANY="
set "WORKLOAD=NativeDesktop"
for /f "delims=" %%I in ('vswhere -latest -version 16.0 -products * -property installationPath 2^>nul') do set "VS_ANY=%%I"
for /f "delims=" %%I in ('vswhere -latest -version 16.0 -products * -property productId 2^>nul') do if /i "%%I"=="Microsoft.VisualStudio.Product.BuildTools" set "WORKLOAD=VCTools"
echo.
if defined VS_ANY goto :add

where winget >nul 2>nul || goto :manual
echo Visual Studio Build Tools 2022 can be installed now: from Microsoft, through winget. They take
echo several gigabytes and ask for administrator rights.
call :ask || goto :manual
winget install --id Microsoft.VisualStudio.2022.BuildTools --exact --source winget --override "--passive --wait --norestart --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended"
echo.
goto :check

:add
echo Visual Studio is there, but not all of its part for C++:
echo "%VS_ANY%"
echo It can be added now by the installer of Visual Studio. This may take several gigabytes and asks
echo for administrator rights. Close Visual Studio first.
call :ask || goto :manual
powershell -NoProfile -Command "exit (Start-Process -Verb RunAs -Wait -PassThru -FilePath (${env:ProgramFiles(x86)} + '\Microsoft Visual Studio\Installer\setup.exe') -ArgumentList ('modify --installPath ' + [char]34 + $env:VS_ANY + [char]34 + ' --add Microsoft.VisualStudio.Workload.' + $env:WORKLOAD + ' --includeRecommended --passive --norestart')).ExitCode"
echo.
goto :check

:ask
choice /c YN /m "Install"
if errorlevel 2 exit /b 1
if errorlevel 1 exit /b 0
exit /b 1

:manual
echo.
echo To do it by hand, install "Build Tools for Visual Studio" with "Desktop development with C++":
echo   https://visualstudio.microsoft.com/visual-cpp-build-tools/
echo and run build.bat again.

:failed
echo.
echo [ERROR] wslpm was not built, see above.
echo.
popd
pause
exit /b 1
