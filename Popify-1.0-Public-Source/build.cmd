@echo off
setlocal
cd /d "%~dp0"
if not defined VSCMD_VER for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do call "%%i\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64
if not exist outputs mkdir outputs
rc /nologo popify.rc || exit /b 1
cl /nologo /std:c++20 /utf-8 /DUNICODE /D_UNICODE /O2 /MT /EHsc /W4 popify.cpp popify.res /Fe:outputs\Popify.exe /link /MANIFEST:EMBED /SUBSYSTEM:WINDOWS windowsapp.lib user32.lib shell32.lib advapi32.lib ole32.lib gdi32.lib comctl32.lib uuid.lib

