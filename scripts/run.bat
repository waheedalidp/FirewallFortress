@echo off
rem Run from repository root under DOS or DOSBox.
if not exist build\FORTRESS.EXE goto missing
build\FORTRESS.EXE
goto end
:missing
echo Build FORTRESS.EXE first.
:end
