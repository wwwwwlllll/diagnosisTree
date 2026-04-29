@echo off
echo ========================================
echo FTA Diagnosis Tree Build Script
echo ========================================
echo.

set QT_DIR=D:\Qt\Qt5.14.2\5.14.2\mingw73_64
set MINGW_DIR=D:\Qt\Qt5.14.2\Tools\mingw730_64
set PATH=%QT_DIR%\bin;%MINGW_DIR%\bin;%PATH%

echo Qt Directory: %QT_DIR%
echo MinGW Directory: %MINGW_DIR%
echo.

set BUILD_TYPE=debug
if /I "%1"=="release" (
    set BUILD_TYPE=release
)

set BUILD_DIR=build_%BUILD_TYPE%
echo Build Type: %BUILD_TYPE%
echo Build Directory: %BUILD_DIR%
echo.

echo Creating build directory...
if not exist %BUILD_DIR% mkdir %BUILD_DIR%
cd %BUILD_DIR%

echo.
echo Running qmake...
echo ----------------------------------------
if /I "%BUILD_TYPE%"=="release" (
    %QT_DIR%\bin\qmake.exe ..\diagnosisTree.pro -spec win32-g++ "CONFIG+=release"
) else (
    %QT_DIR%\bin\qmake.exe ..\diagnosisTree.pro -spec win32-g++ "CONFIG+=debug"
)

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo ERROR: qmake failed!
    cd ..
    pause
    exit /b 1
)

echo.
echo Running mingw32-make...
echo ----------------------------------------
%MINGW_DIR%\bin\mingw32-make.exe -j4

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo ERROR: Build failed!
    cd ..
    pause
    exit /b 1
)

echo.
echo ========================================
echo BUILD SUCCESSFUL!
echo ========================================
echo.
echo Executable location: %CD%\%BUILD_TYPE%\diagnosisTree.exe
echo.

cd ..
pause