@echo off
cd /d "%~dp0"
gcc -std=c11 -Wall -Wextra -O2 src\inventory.c src\windows_app.c -mwindows -luser32 -lgdi32 -o Inventory.exe
if errorlevel 1 exit /b 1
gcc -std=c11 -Wall -Wextra -O2 src\inventory.c src\console_app.c -o InventoryConsole.exe
pause
