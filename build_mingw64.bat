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

echo Creating build directory...
if not exist build mkdir build
cd build

echo.
echo Running qmake...
echo ----------------------------------------
%QT_DIR%\bin\qmake.exe ..\diagnosisTree.pro -spec win32-g++ "CONFIG+=debug"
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
echo Executable location: %CD%\debug\diagnosisTree.exe
echo.

cd ..
pause