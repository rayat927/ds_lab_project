#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "inventory.h"

enum { ID_LIST = 100, ID_FIND, ID_IN, ID_OUT, ID_UNDO, ID_ADD, ID_SAVE };
static Inventory inv;
static HWND window, list, detail, history, status, find_box, amount, id_box, name_box, qty_box;
static HFONT font;
static int selected, dirty;
static char path[MAX_PATH];

static HWND control(const char *cls, const char *text, DWORD style, DWORD ex,
                    int x, int y, int w, int h, int id) {
    HWND c = CreateWindowExA(ex, cls, text, WS_CHILD | WS_VISIBLE | style,
                           x, y, w, h, window, (HMENU)(INT_PTR)id, GetModuleHandleA(NULL), NULL);
    SendMessageA(c, WM_SETFONT, (WPARAM)font, TRUE);
    return c;
}
static void label(const char *text, int x, int y, int w) {
    control("STATIC", text, 0, 0, x, y, w, 22, 0);
}
static HWND edit(int x, int y, int w, int limit) {
    HWND c = control("EDIT", "", WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, x, y, w, 26, 0);
    SendMessageA(c, EM_SETLIMITTEXT, limit, 0);
    return c;
}
static void button(const char *text, int x, int y, int w, int id) {
    control("BUTTON", text, WS_TABSTOP, 0, x, y, w, 30, id);
}
static int number(HWND c, int *n) {
    char text[32];
    GetWindowTextA(c, text, sizeof text);
    return inv_parse(text, n);
}
static void show_details(void) {
    char text[2048], row[100];
    int i, count;
    if (selected) {
        Product *p = &inv.products[selected];
        snprintf(text, sizeof text, "ID: %d\r\nName: %s\r\nStock: %d units\r\n%s", p->id, p->name, p->quantity,
                 p->quantity <= 5 ? "LOW STOCK (5 or fewer)" : "In stock");
    } else strcpy(text, "Select a product.");
    SetWindowTextA(detail, text);
    snprintf(text, sizeof text, "Undoable changes: %d / %d\r\nNewest first (LIFO)\r\n", inv.top, MAX_HISTORY);
    count = inv.top > 12 ? inv.top - 12 : 0;
    for (i = inv.top - 1; i >= count; --i) {
        Change *c = &inv.history[i];
        snprintf(row, sizeof row, "#%d: %d -> %d\r\n", c->id, c->before, c->after);
        strcpy(text + strlen(text), row);
    }
    SetWindowTextA(history, text);
}
static void refresh(void) {
    int order[MAX_PRODUCTS], n = inv_sorted(&inv, order), i, pos;
    char text[100];
    SendMessageA(list, LB_RESETCONTENT, 0, 0);
    for (i = 0; i < n; ++i) {
        Product *p = &inv.products[order[i]];
        snprintf(text, sizeof text, "%d | %s | %d%s", p->id, p->name, p->quantity, p->quantity <= 5 ? " [LOW]" : "");
        pos = (int)SendMessageA(list, LB_ADDSTRING, 0, (LPARAM)text);
        if (pos >= 0) {
            SendMessageA(list, LB_SETITEMDATA, pos, order[i]);
            if (order[i] == selected) SendMessageA(list, LB_SETCURSEL, pos, 0);
        }
    }
    show_details();
}
static void command(int id) {
    int n, q, i, ok = 0;
    char name[NAME_SIZE];
    const char *msg = "Invalid input or operation.";
    if (id == ID_FIND) {
        if (number(find_box, &n) && (i = inv_find(&inv, n)) != 0) {
            selected = i;
            refresh();
            msg = "Product found using hash table.";
        } else msg = "Product ID not found.";
    } else if (id == ID_ADD) {
        GetWindowTextA(name_box, name, sizeof name);
        if (number(id_box, &n) && number(qty_box, &q) && inv_add(&inv, n, name, q)) {
            selected = inv_find(&inv, n);
            ok = 1;
            msg = "Product added to hash table and BST.";
        } else msg = "Add failed: check ID, name, quantity, duplicate ID and capacity.";
    } else if (id == ID_IN || id == ID_OUT) {
        if (selected && number(amount, &n) && n > 0 && inv_update(&inv, inv.products[selected].id, id == ID_IN ? n : -n)) {
            ok = 1;
            msg = "Stock updated; previous quantity pushed onto stack.";
        } else msg = "Update failed: check selection, amount, stock limit and undo capacity.";
    } else if (id == ID_UNDO) {
        if (inv.top) selected = inv_find(&inv, inv.history[inv.top - 1].id);
        if (inv_undo(&inv)) { ok = 1; msg = "Last stock update undone (stack pop)."; }
        else msg = "Nothing to undo.";
    } else if (id == ID_SAVE) {
        if (inv_save(&inv, path)) { dirty = 0; msg = "Inventory saved."; }
        else msg = "Save failed. Existing file retained if replacement failed.";
    }
    if (ok) {
        dirty = 1;
        refresh();
        if (inv_save(&inv, path)) dirty = 0;
        else msg = "Changed in memory; save failed. Use Save to retry.";
    }
    SetWindowTextA(status, msg);
}
static void layout(void) {
    font = CreateFontA(-16,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Segoe UI");
    label("INVENTORY MANAGEMENT SYSTEM", 16, 12, 650);
    label("Search product ID", 16, 48, 180);
    find_box = edit(16, 72, 200, 10);
    button("Find", 226, 70, 112, ID_FIND);
    label("Product catalog (BST order)", 16, 114, 330);
    list = control("LISTBOX", "", LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | WS_VSCROLL | WS_TABSTOP, WS_EX_CLIENTEDGE, 16, 138, 322, 230, ID_LIST);
    label("Selected product", 354, 48, 360);
    detail = control("EDIT", "", ES_MULTILINE | ES_READONLY, WS_EX_CLIENTEDGE, 354, 72, 416, 112, 0);
    label("Quantity to add / remove", 354, 192, 300);
    amount = edit(354, 216, 126, 10);
    button("Stock in", 490, 214, 130, ID_IN);
    button("Stock out", 630, 214, 140, ID_OUT);
    label("Stock change history (Stack)", 354, 254, 416);
    history = control("EDIT", "", ES_MULTILINE | ES_READONLY | WS_VSCROLL, WS_EX_CLIENTEDGE, 354, 278, 416, 150, 0);
    button("Undo last update", 354, 438, 200, ID_UNDO);
    button("Save", 564, 438, 206, ID_SAVE);
    label("Add new product", 16, 380, 322);
    label("ID", 16, 410, 90);
    label("Name", 112, 410, 226);
    id_box = edit(16, 433, 86, 10);
    name_box = edit(112, 433, 226, NAME_SIZE - 1);
    label("Initial stock", 16, 470, 140);
    qty_box = edit(16, 494, 140, 10);
    button("Add product", 166, 492, 172, ID_ADD);
    status = control("STATIC", "Ready", SS_LEFT, 0, 16, 535, 754, 44, 0);
}
static LRESULT CALLBACK procedure(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_CREATE) { window = hwnd; layout(); return 0; }
    if (msg == WM_COMMAND) {
        if (LOWORD(wp) == ID_LIST && HIWORD(wp) == LBN_SELCHANGE) {
            LRESULT pos = SendMessageA(list, LB_GETCURSEL, 0, 0);
            selected = pos < 0 ? 0 : (int)SendMessageA(list, LB_GETITEMDATA, (WPARAM)pos, 0);
            show_details();
        } else if (HIWORD(wp) == BN_CLICKED && LOWORD(wp) >= ID_FIND && LOWORD(wp) <= ID_SAVE) command(LOWORD(wp));
        return 0;
    }
    if (msg == WM_CLOSE) {
        if (dirty && !inv_save(&inv, path) && MessageBoxA(hwnd,"Save failed. Exit anyway?","Unsaved data",MB_YESNO | MB_ICONWARNING) != IDYES) return 0;
        DestroyWindow(hwnd);
        return 0;
    }
    if (msg == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcA(hwnd, msg, wp, lp);
}
int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR cmd, int show) {
    WNDCLASSA wc;
    RECT rect = {0, 0, 786, 586};
    MSG event;
    HWND hwnd;
    char *slash;
    DWORD len, attr;
    int result;
    (void)previous; (void)cmd;
    inv_init(&inv);
    len = GetModuleFileNameA(NULL, path, MAX_PATH);
    if (!len || len >= MAX_PATH) return 1;
    slash = strrchr(path, '\\');
    if (!slash || (size_t)(slash - path) + sizeof "\\inventory.txt" + 4 > sizeof path) return 1;
    strcpy(slash + 1, "inventory.txt");
    attr = GetFileAttributesA(path);
    if (attr == INVALID_FILE_ATTRIBUTES) {
        if (GetLastError() != ERROR_FILE_NOT_FOUND && GetLastError() != ERROR_PATH_NOT_FOUND) return 1;
        inv_seed(&inv);
        dirty = 1;
    } else if (!inv_load(&inv, path)) {
        MessageBoxA(NULL,"Invalid or unreadable inventory file. Original preserved.","Startup error",MB_OK | MB_ICONERROR);
        return 1;
    }
    memset(&wc, 0, sizeof wc);
    wc.lpfnWndProc = procedure;
    wc.hInstance = instance;
    wc.lpszClassName = "InventoryWindow";
    wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    if (!RegisterClassA(&wc)) return 1;
    AdjustWindowRect(&rect, WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, FALSE);
    hwnd = CreateWindowExA(WS_EX_CONTROLPARENT, wc.lpszClassName, "Inventory Management System", WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                           CW_USEDEFAULT,CW_USEDEFAULT,rect.right-rect.left,rect.bottom-rect.top,NULL,NULL,instance,NULL);
    if (!hwnd) return 1;
    selected = inv_find(&inv, 101);
    refresh();
    ShowWindow(hwnd, show);
    UpdateWindow(hwnd);
    while ((result = GetMessageA(&event, NULL, 0, 0)) > 0) {
        if (!IsDialogMessageA(hwnd, &event)) { TranslateMessage(&event); DispatchMessageA(&event); }
    }
    DeleteObject(font);
    return result < 0 ? 1 : (int)event.wParam;
}
