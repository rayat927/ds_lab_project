# Desktop dashboard guide

Open Inventory.cbp and press F9 (GNU GCC/MinGW). If an old executable is still open, close it first. Use Build > Rebuild if necessary.

- Header: Save inventory saves the same data file as before.
- Summary: Total products, Units in stock, Low-stock products (quantity <= 5) are refreshed after each successful edit or undo.
- Catalog: enter a numeric ID and click Find product; rows are ordered by ID. Click a row to select it. Low stock is red; available stock is green.
- Selected product: enter a positive quantity, then Stock in or Stock out. Invalid changes are rejected.
- Add a product: enter a unique positive ID, initial quantity and name, then click Add product.
- Recent stock changes: newest-first session history; Undo last update restores the previous quantity. Undo history is not saved between sessions.
- Footer shows the result of the last action.

## Source map

All GUI work is in src/windows_app.c: layout() places the native controls; paint_background() draws the dashboard cards; draw_control() paints buttons and list rows; refresh() updates metrics and the BST-sorted catalog; show_details() updates the selected product and history; command() calls the unchanged inventory engine; procedure() handles native Win32 events and color messages. The original documentation's GUI screenshots and line numbers refer to the older UI. The core, console, and tests are unchanged.
