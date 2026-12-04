@echo off
setlocal
pushd "%~dp0"
set "GAME=%~dp0x64\Debug\ConsoleApplication_ConsoleGame.exe"
if not exist "%GAME%" (
    echo Game executable not found. Run build.bat first.
    popd
    exit /b 1
)
if "%~1"=="" (
    "%GAME%" "%~dp0Level\levels.txt"
) else (
    "%GAME%" %*
)
set "RESULT=%errorlevel%"
popd
exit /b %RESULT%
