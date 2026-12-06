@echo off
cd /d "%~dp0"
gcc -std=c11 -Wall -Wextra src\inventory.c tests\test_inventory.c -o test_inventory.exe
if errorlevel 1 exit /b 1
test_inventory.exe
pause
