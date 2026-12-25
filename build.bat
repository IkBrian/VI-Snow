@echo off
rem Builds VI-Snow.dll and runs its self-check. Set MODS_DIR to your runner's mods folder to also install it there.
rem   example:  set MODS_DIR=C:\Games\VODKA\mods  then  build.bat
setlocal
cd /d "%~dp0"
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
if not defined VS (echo Visual Studio C++ build tools not found & exit /b 1)
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1 || exit /b 1
cl /nologo /O2 /MT /EHsc /std:c++20 /LD VI-Snow.cpp /link user32.lib /OUT:VI-Snow.dll || exit /b 1
del VI-Snow.exp VI-Snow.lib VI-Snow.obj 2>nul
for /f %%e in ('powershell -NoProfile -Command "(Start-Process rundll32 -ArgumentList 'VI-Snow.dll,Test' -Wait -PassThru).ExitCode"') do set RC=%%e
if not "%RC%"=="0" (echo Self-check FAILED, see VI-Snow.log & exit /b 1)
echo Self-check passed
if defined MODS_DIR copy /y VI-Snow.dll "%MODS_DIR%\" >nul && echo Installed to %MODS_DIR%
