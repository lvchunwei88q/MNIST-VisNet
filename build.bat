@echo off
rem Build script: loads the MSVC environment, then configures and builds with Ninja.
rem Usage: build.bat [release|debug]   (default: release)

setlocal
set "CFG=%~1"
if "%CFG%"=="" set "CFG=release"

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto :no_vs

for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSPATH=%%i"
if not defined VSPATH goto :no_vs

call "%VSPATH%\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 goto :no_vs

cd /d "%~dp0"

cmake --preset %CFG%
if errorlevel 1 exit /b 1

cmake --build --preset %CFG%
if errorlevel 1 exit /b 1

echo.
echo built: build\%CFG%\mnist_server.exe
exit /b 0

:no_vs
echo [error] MSVC toolset not found. Install Visual Studio with "Desktop development with C++".
exit /b 1