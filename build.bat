@echo off
setlocal EnableExtensions
cd /d "%~dp0"

rem ============================================================
rem  MaskedCustom - x64 Release build
rem  Usage:
rem    build.bat            (double-click friendly; pauses)
rem    build.bat nopause    (no pause; usable from a terminal)
rem
rem  Optional: set RDR2_SDK before running if your SDK is elsewhere.
rem ============================================================

set "NOPAUSE="
if /I "%~1"=="nopause" set "NOPAUSE=1"

if not defined RDR2_SDK set "RDR2_SDK=%~dp0..\rdr2_scriptHook_sdk"
if not exist "%RDR2_SDK%\inc\natives.h" (
    echo [ERROR] SDK not found: "%RDR2_SDK%"
    echo         Set RDR2_SDK to the folder containing inc\ and lib\.
    goto :fail
)

set "PROJECT=MaskedCustom.vcxproj"
set "CONFIG=Release"
set "PLATFORM=x64"
set "OUTDIR=build\%CONFIG%"
set "OUTPUTDIR=output"

rem Consistency check: script.h includes main.h/types.h/enums.h. The compiler
rem must pick these up from YOUR ScriptHookRDR2 SDK (inc\), not from sdk\.
for %%H in (main.h types.h enums.h nativeCaller.h) do (
    if not exist "%RDR2_SDK%\inc\%%H" (
        echo [ERROR] Missing SDK header: "%RDR2_SDK%\inc\%%H"
        echo         The download from dev-c.com should contain inc\ with all SDK headers.
        goto :fail
    )
)
if not exist "%RDR2_SDK%\lib\ScriptHookRDR2.lib" (
    echo [ERROR] Missing "%RDR2_SDK%\lib\ScriptHookRDR2.lib"
    goto :fail
)

if not exist "%PROJECT%" (
    echo [ERROR] Project not found: "%PROJECT%"
    goto :fail
)

set "MSBUILD="
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "%VSWHERE%" (
    for /f "usebackq delims=" %%I in (`"%VSWHERE%" -latest -products * -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe 2^>nul`) do set "MSBUILD=%%I"
)

if not defined MSBUILD (
    for %%P in (
        "%ProgramFiles%\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe"
        "%ProgramFiles%\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe"
        "%ProgramFiles%\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe"
        "%ProgramFiles%\Microsoft Visual Studio\2022\Enterprise\MSBuild\Current\Bin\MSBuild.exe"
        "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe"
        "%ProgramFiles(x86)%\Microsoft Visual Studio\18\BuildTools\MSBuild\Current\Bin\MSBuild.exe"
    ) do (
        if not defined MSBUILD if exist "%%~P" set "MSBUILD=%%~P"
    )
)

if not defined MSBUILD (
    for /f "delims=" %%I in ('where msbuild 2^>nul') do if not defined MSBUILD set "MSBUILD=%%I"
)

if not defined MSBUILD (
    echo [ERROR] MSBuild not found. Install Visual Studio Build Tools with the C++ workload.
    goto :fail
)

echo ============================================================
echo  Project : %PROJECT%
echo  Config  : %CONFIG% / %PLATFORM%
echo  SDK     : %RDR2_SDK%
echo  MSBuild : %MSBUILD%
echo ============================================================
echo.

"%MSBUILD%" "%PROJECT%" /nologo /m /v:minimal /p:Configuration=%CONFIG% /p:Platform=%PLATFORM% /p:RDR2SdkRoot="%RDR2_SDK%"
if errorlevel 1 goto :fail

if not exist "%OUTDIR%\MaskedCustom.dll" (
    echo [ERROR] Build reported success but "%OUTDIR%\MaskedCustom.dll" is missing.
    goto :fail
)

if not exist "%OUTPUTDIR%" mkdir "%OUTPUTDIR%"
copy /Y "%OUTDIR%\MaskedCustom.dll" "%OUTPUTDIR%\script.asi" >nul
if errorlevel 1 (
    echo [ERROR] Could not write "%OUTPUTDIR%\script.asi".
    goto :fail
)
copy /Y "MaskedCustom.ini" "%OUTPUTDIR%\MaskedCustom.ini" >nul

echo.
echo [OK] Built: %OUTDIR%\MaskedCustom.dll
echo [OK] ASI  : %OUTPUTDIR%\script.asi
echo [OK] INI  : %OUTPUTDIR%\MaskedCustom.ini
echo.
echo Edit script.cpp / MaskedCustom.ini, then run this file again.
if not defined NOPAUSE pause
exit /b 0

:fail
echo.
echo [BUILD FAILED]
if not defined NOPAUSE pause
exit /b 1