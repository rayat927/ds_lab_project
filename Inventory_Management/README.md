# Inventory Management System (C11)

Open `Inventory.cbp` in Code::Blocks with MinGW GCC, then press F9. Alternatively launch the included `Inventory.exe` (64-bit Windows). `InventoryConsole.cbp` opens the terminal edition. Each project has its own entry point; do not combine them into a single build target.

## Features
- Unique positive numeric product ID; name 1–47 bytes, no pipes or line breaks; initial quantity 0–1,000,000.
- Search by ID via hash table with 31 buckets and index-based separate chaining.
- Product catalog sorted by numeric ID through an unbalanced BST and in-order traversal.
- Stock in/out with range checks, no negative quantities.
- Undo the most recent successful stock update via LIFO stack. Adding products is not undoable. Maximum 200 products and 200 pending undo records. History is session-only; latest 12 displayed in GUI.
- Low stock threshold: 5 units or fewer. Demo products only on first run.
- Automatically saves after successful changes, with explicit Save and retry on close. GUI data is `inventory.txt` beside the executable, console data is `inventory_console.txt` in its working directory. These are separate datasets. On restarting, products and quantities persist; undo stack resets.
- Save uses a temporary file and replacement; malformed file load does not replace existing in-memory data. Single-user application, no concurrent edits, database, authentication, product deletion or sales accounting. ANSI Win32 UI: English names recommended.

## Files
`src/inventory.h`: shared types; `src/inventory.c`: algorithms and persistence; `src/windows_app.c`: Win32 GUI; `src/console_app.c`: console; `tests/test_inventory.c`: automated checks. `tools/cross_win64` is optional executable reproduction tooling, not needed for Code::Blocks.

## Verification
Linux GCC sanitizer tests and a console smoke test were executed. Windows x64 executable cross-built with Clang/LLD and PE format checked. Windows GUI and Code::Blocks IDE not runtime-tested here. Use normal Windows GCC build scripts if desired.

## Desktop UI refresh
The desktop now uses a native C/Win32 dashboard with three live stock metrics, a custom-drawn BST catalog, distinct stock actions, product creation and a recent-change panel. No new libraries or build options are required. The GUI saves to the same inventory.txt location and retains the original engine and console application. The fixed-size window is designed for a 960 x 656 client area. The original Bangla manual predates this layout; its GUI illustrations and windows_app.c line numbers are no longer current. See docs/UI_GUIDE.md for the new interface and code map.
