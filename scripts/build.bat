@echo off
rem Run from repository root in DOS; select MASM or TASM route.
if "%1"=="TASM" goto tasm
if "%1"=="MASM" goto masm
echo Usage: scripts\build.bat MASM or TASM
goto end
:masm
if not exist build\nul mkdir build
masm src\main.asm,build\main.obj,build\main.lst;
if errorlevel 1 goto fail
link build\main.obj,build\FORTRESS.EXE;
if errorlevel 1 goto fail
goto ok
:tasm
if not exist build\nul mkdir build
tasm src\main.asm,build\main.obj,build\main.lst
if errorlevel 1 goto fail
tlink build\main.obj,build\FORTRESS.EXE
if errorlevel 1 goto fail
goto ok
:fail
echo BUILD FAILED
goto end
:ok
echo Build complete: build\FORTRESS.EXE
:end
