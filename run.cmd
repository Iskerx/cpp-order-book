@echo off
setlocal
cd /d "%~dp0"
where cmake >nul 2>nul
if errorlevel 1 (
    for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -find Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe`) do set "PATH=%%~dpi;%PATH%"
)
cmake -S . -B build || exit /b 1
cmake --build build --config Release || exit /b 1
ctest --test-dir build -C Release --output-on-failure || exit /b 1
set "app=build\Release\order_book.exe"
if not exist "%app%" set "app=build\order_book.exe"
if "%~1"=="" (
    "%app%" examples\orders.csv
) else (
    "%app%" "%~1"
)
exit /b %errorlevel%
