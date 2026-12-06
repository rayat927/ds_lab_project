#!/bin/sh
# Optional reproduction of the included executable using Clang + LLD on Linux.
# Not needed for Windows: use build_windows.bat with normal SDK headers instead.
set -eu
HERE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(CDPATH= cd -- "$HERE/../.." && pwd)
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
cd "$TMP"
for dll in kernel32 user32 gdi32 msvcrt; do
    lld-link /lib /def:"$HERE/$dll.def" /machine:x64 /out:"$dll.lib"
done
for src in "$ROOT/src/inventory.c" "$ROOT/src/windows_app.c" "$HERE/bootstrap.c"; do
    clang --target=x86_64-pc-windows-msvc -ffreestanding -fno-stack-protector -std=c11 -Wall -Wextra -Werror -O2 -I"$HERE/include" -c "$src" -o "$(basename "$src" .c).obj"
done
lld-link /subsystem:windows /entry:mainCRTStartup /nodefaultlib /machine:x64 /out:"$ROOT/Inventory.exe" inventory.obj windows_app.obj bootstrap.obj kernel32.lib user32.lib gdi32.lib msvcrt.lib
printf 'Built %s\n' "$ROOT/Inventory.exe"
