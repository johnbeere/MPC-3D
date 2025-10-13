@echo off
echo Building WindowInspector...
echo.

REM Try to find and setup VS environment
if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" (
    call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat" (
    call "C:\Program Files\Microsoft Visual Studio\2022\Professional\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat" (
    call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
) else (
    echo ERROR: Could not find Visual Studio.
    echo Please run this from a Visual Studio Developer Command Prompt.
    echo Or manually run vcvars64.bat first.
    pause
    exit /b 1
)

cl.exe /nologo /W3 /EHsc WindowInspector.cpp /FeWindowInspector.exe user32.lib psapi.lib

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Build successful! WindowInspector.exe created.
    echo.
    echo To use:
    echo 1. Open Chrome in fullscreen 3D mode
    echo 2. Run: WindowInspector.exe ^> chrome_output.txt
    echo 3. Repeat for VLC and MPC-3D
) else (
    echo.
    echo Build failed.
)

pause
