@echo off
FORTRESS.EXE /TEST > RESULT.TXT
if errorlevel 1 goto failed
echo FF_DOS_RETURN_OK>>RESULT.TXT
goto end
:failed
echo FF_DOS_RETURN_FAIL>>RESULT.TXT
:end
exit
