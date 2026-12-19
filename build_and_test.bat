@echo off
setlocal
cd /d "%~dp0"
where gcc >nul 2>&1
if errorlevel 1 (
    echo GCC not found. Install MinGW-w64 GCC and add its bin directory to PATH.
    pause
    exit /b 1
)
set "CORE=src\smath.c src\key_setup.c src\iv_setup.c src\LFSR.c src\FSM.c src\gen_key_stream.c src\sosemanuk.c"
set "TESTS=tests\test_main.c tests\test_math.c tests\test_key_setup.c tests\test_iv_setup.c tests\test_LFSR.c tests\test_fsm.c tests\test_gen_key_stream.c tests\test_system.c"
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic -Iinclude %CORE% src\main.c -o sosemanuk_demo.exe
if errorlevel 1 goto fail
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic -Iinclude %CORE% %TESTS% -o sosemanuk_tests.exe
if errorlevel 1 goto fail
sosemanuk_tests.exe
if errorlevel 1 goto fail
sosemanuk_demo.exe
if errorlevel 1 goto fail
echo BUILD AND TEST PASSED
pause
exit /b 0
:fail
echo BUILD OR TEST FAILED
pause
exit /b 1
