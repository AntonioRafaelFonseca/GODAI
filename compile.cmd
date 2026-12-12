@echo off
cls
setlocal enableextensions enabledelayedexpansion

:: Project Root Directory
set "PROJECT_DIR=%~dp0"
cd /d "%PROJECT_DIR%"

:: Output executable name
set "EXE_NAME=main.exe"

:: Raylib Installation Paths (Adjust if raylib is located elsewhere)
set "RAYLIB_DIR=C:\raylib\raylib\src"

:: Compiler Flags (-I goes here, including Raylib headers)
set "CXXFLAGS=-std=c++17 -Wall -Wextra -Wno-missing-field-initializers -I. -IBattling -IPlayer -Irendering -IscreenFrag -Iassets -IXML_Parsing\src -I"%RAYLIB_DIR%""

:: Linker Flags (-L library search path and -l linked libraries)
set "LDFLAGS=-L"%RAYLIB_DIR%" -lraylib -lopengl32 -lgdi32 -lwinmm"

:: Source Files
set "SOURCES=main.cpp Battling\battle.cpp Battling\battler.cpp Player\player.cpp screenFrag\screen.cpp XML_Parsing\src\pugixml.cpp"

echo ===================================================
echo Building %EXE_NAME%...
echo ===================================================

g++ %CXXFLAGS% %SOURCES% -o %EXE_NAME% %LDFLAGS% -w

if %ERRORLEVEL% NEQ 0 (
    echo.
    echo [ERROR] Compilation failed with error code %ERRORLEVEL%.
    pause
    start "cmd.exe" "compile" && exit
)

echo.
echo [SUCCESS] Compilation successful! Generated %EXE_NAME%.
echo ===================================================
pause

cls

echo ===================================================
echo                       STARTING
echo ===================================================

"main.exe"