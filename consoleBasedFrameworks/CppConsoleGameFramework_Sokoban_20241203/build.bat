@echo off
setlocal
set "MSBUILD="
where msbuild >nul 2>nul
if not errorlevel 1 set "MSBUILD=msbuild"
if not defined MSBUILD (
    if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" (
        for /f "usebackq tokens=*" %%I in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.Component.MSBuild -find "MSBuild\Current\Bin\MSBuild.exe"`) do set "MSBUILD=%%I"
    )
)
if not defined MSBUILD (
    echo MSBuild not found. Open a Visual Studio Developer Command Prompt and try again.
    exit /b 1
)
"%MSBUILD%" "%~dp0CppConsoleGame.sln" /m /p:Configuration=Debug /p:Platform=x64
exit /b %errorlevel%
