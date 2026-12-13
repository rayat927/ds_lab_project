#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "inventory.h"

enum { ID_LIST = 100, ID_FIND, ID_IN, ID_OUT, ID_UNDO, ID_ADD, ID_SAVE };
static Inventory inv;
static HWND window, list, detail, history, status, find_box, amount, id_box, name_box, qty_box;
/* Native Win32 dashboard palette; all application logic remains in inventory.c. */
#define BG       RGB(241,245,249)
#define WHITE    RGB(255,255,255)
#define INK      RGB(21,35,52)
#define MUTED    RGB(91,108,128)
#define NAVY     RGB(21,35,52)
#define ACCENT   RGB(37,99,235)
#define GREEN    RGB(15,118,90)
#define RED      RGB(174,50,56)
#define LINE     RGB(221,228,236)
#define SELECTED RGB(231,240,255)
static HFONT font, bold_font, title_font, metric_font;
static HBRUSH bg_brush, white_brush, navy_brush;
static HWND heading, subtitle, product_count, unit_count, low_count;
static int selected, dirty;
static char path[MAX_PATH];

static HWND control(const char *cls, const char *text, DWORD style, DWORD ex,
                    int x, int y, int w, int h, int id) {
    HWND c = CreateWindowExA(ex, cls, text, WS_CHILD | WS_VISIBLE | style,
                           x, y, w, h, window, (HMENU)(INT_PTR)id, GetModuleHandleA(NULL), NULL);
    SendMessageA(c, WM_SETFONT, (WPARAM)font, TRUE);
    return c;
}
static HWND label(const char *text, int x, int y, int w, int h, HFONT face) {
    HWND c = control("STATIC", text, SS_LEFT, 0, x, y, w, h, 0);
    SendMessageA(c, WM_SETFONT, (WPARAM)face, TRUE);
    return c;
}
static HWND edit(int x, int y, int w, int limit) {
    HWND c = control("EDIT", "", WS_TABSTOP | ES_AUTOHSCROLL | WS_BORDER, 0, x, y, w, 30, 0);
    SendMessageA(c, EM_SETLIMITTEXT, limit, 0);
    return c;
}
static void button(const char *text, int x, int y, int w, int id) {
    control("BUTTON", text, WS_TABSTOP | BS_OWNERDRAW, 0, x, y, w, 32, id);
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
        snprintf(text, sizeof text, "%s\r\nID: %d  |  %d units\r\n%s", p->name, p->id, p->quantity,
                 p->quantity <= 5 ? "Low stock - reorder recommended" : "In stock");
    } else strcpy(text, "Select a product.");
    SetWindowTextA(detail, text);
    snprintf(text, sizeof text, "%d undoable changes  |  Newest first (LIFO)\r\n", inv.top);
    count = inv.top > 12 ? inv.top - 12 : 0;
    for (i = inv.top - 1; i >= count; --i) {
        Change *c = &inv.history[i];
        snprintf(row, sizeof row, "#%d: %d -> %d\r\n", c->id, c->before, c->after);
        strcpy(text + strlen(text), row);
    }
    SetWindowTextA(history, text);
}
static void refresh(void) {
    int order[MAX_PRODUCTS], n = inv_sorted(&inv, order), i, pos, total = 0, low = 0;
    char text[100];
    SendMessageA(list, LB_RESETCONTENT, 0, 0);
    for (i = 0; i < n; ++i) {
        Product *p = &inv.products[order[i]];
        total += p->quantity;
        if (p->quantity <= 5) ++low;
        snprintf(text, sizeof text, "%d | %s | %d%s", p->id, p->name, p->quantity, p->quantity <= 5 ? " [LOW]" : "");
        pos = (int)SendMessageA(list, LB_ADDSTRING, 0, (LPARAM)text);
        if (pos >= 0) {
            SendMessageA(list, LB_SETITEMDATA, pos, order[i]);
            if (order[i] == selected) SendMessageA(list, LB_SETCURSEL, pos, 0);
        }
    }
    snprintf(text, sizeof text, "%d", n);
    SetWindowTextA(product_count, text);
    snprintf(text, sizeof text, "%d", total);
    SetWindowTextA(unit_count, text);
    snprintf(text, sizeof text, "%d", low);
    SetWindowTextA(low_count, text);
    InvalidateRect(list, NULL, TRUE);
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
/* Paint cards and owner-drawn controls without external GUI dependencies. */
static void fill(HDC dc, RECT r, COLORREF color) {
    HBRUSH brush = CreateSolidBrush(color);
    if (brush) { FillRect(dc, &r, brush); DeleteObject(brush); }
}
static void card(HDC dc, int x, int y, int w, int h) {
    RECT r = {x, y, x+w, y+h};
    HBRUSH border = CreateSolidBrush(LINE);
    fill(dc, r, WHITE);
    if (border) { FrameRect(dc, &r, border); DeleteObject(border); }
}
static void paint_background(HDC dc) {
    RECT r;
    GetClientRect(window, &r);
    fill(dc, r, BG);
    r = (RECT){0,0,960,80};
    fill(dc, r, NAVY);
    card(dc,20,96,294,80);
    card(dc,333,96,294,80);
    card(dc,646,96,294,80);
    card(dc,20,192,540,270);
    card(dc,20,474,540,140);
    card(dc,576,192,364,224);
    card(dc,576,430,364,184);
}
static void draw_text(HDC dc, const char *text, RECT r, COLORREF color, HFONT face, UINT flags) {
    HGDIOBJ old = SelectObject(dc, face);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    DrawTextA(dc, text, -1, &r, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX | flags);
    SelectObject(dc, old);
}
static void draw_control(const DRAWITEMSTRUCT *d) {
    RECT r = d->rcItem, cell;
    if (d->CtlType == ODT_BUTTON) {
        char text[64];
        COLORREF bg = SELECTED, fg = ACCENT;
        if (d->CtlID == ID_ADD || d->CtlID == ID_FIND || d->CtlID == ID_SAVE) { bg = ACCENT; fg = WHITE; }
        if (d->CtlID == ID_IN) { bg = GREEN; fg = WHITE; }
        if (d->CtlID == ID_OUT) { bg = RGB(255,237,237); fg = RED; }
        if (d->itemState & ODS_SELECTED) { bg = NAVY; fg = WHITE; }
        fill(d->hDC, r, bg);
        GetWindowTextA(d->hwndItem, text, sizeof text);
        draw_text(d->hDC, text, r, fg, bold_font, DT_CENTER);
        if (d->itemState & ODS_FOCUS) {
            r.left += 3; r.top += 3; r.right -= 3; r.bottom -= 3;
            DrawFocusRect(d->hDC, &r);
        }
    } else if (d->CtlType == ODT_LISTBOX && d->CtlID == ID_LIST) {
        int i = (int)d->itemData;
        int active = (d->itemState & ODS_SELECTED) != 0;
        char number_text[32];
        COLORREF bg = active ? SELECTED : (d->itemID % 2 ? RGB(248,250,252) : WHITE);
        fill(d->hDC, r, bg);
        if (d->itemID == (UINT)-1 || i <= 0 || i > inv.count) return;
        Product *p = &inv.products[i];
        if (active) { cell = r; cell.right = cell.left + 3; fill(d->hDC, cell, ACCENT); }
        cell = r; cell.left += 12; cell.right = r.left+80;
        snprintf(number_text, sizeof number_text, "%d", p->id);
        draw_text(d->hDC, number_text, cell, MUTED, font, DT_LEFT);
        cell.left = r.left+88; cell.right = r.left+284;
        draw_text(d->hDC, p->name, cell, INK, bold_font, DT_LEFT);
        cell.left = r.left+296; cell.right = r.left+370;
        snprintf(number_text, sizeof number_text, "%d", p->quantity);
        draw_text(d->hDC, number_text, cell, INK, font, DT_LEFT);
        cell.left = r.left+386; cell.right = r.right-5;
        draw_text(d->hDC, p->quantity <= 5 ? "Low stock" : "In stock", cell,
                  p->quantity <= 5 ? RED : GREEN, bold_font, DT_LEFT);
        if (d->itemState & ODS_FOCUS) DrawFocusRect(d->hDC, &r);
    }
}
static HFONT make_font(int size, int weight) {
    return CreateFontA(-size,0,0,0,weight,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,"Segoe UI");
}
static void layout(void) {
    font = make_font(15, FW_NORMAL);
    bold_font = make_font(15, FW_SEMIBOLD);
    title_font = make_font(27, FW_SEMIBOLD);
    metric_font = make_font(28, FW_SEMIBOLD);
    bg_brush = CreateSolidBrush(BG);
    white_brush = CreateSolidBrush(WHITE);
    navy_brush = CreateSolidBrush(NAVY);
    heading = label("Inventory / Overview",24,10,680,36,title_font);
    subtitle = label("Manage products, stock and recent changes",25,48,680,23,font);
    button("Save inventory",806,24,126,ID_SAVE);

    label("Total products",36,106,260,22,bold_font);
    product_count = label("0",36,130,260,38,metric_font);
    label("Units in stock",349,106,260,22,bold_font);
    unit_count = label("0",349,130,260,38,metric_font);
    label("Low-stock products",662,106,260,22,bold_font);
    low_count = label("0",662,130,260,38,metric_font);

    label("Product catalog",36,202,400,25,bold_font);
    label("Search by product ID",36,229,250,20,font);
    find_box = edit(36,250,380,10);
    button("Find product",428,249,116,ID_FIND);
    label("ID",48,286,70,20,bold_font);
    label("PRODUCT",124,286,200,20,bold_font);
    label("STOCK",332,286,78,20,bold_font);
    label("STATUS",422,286,100,20,bold_font);
    list = control("LISTBOX", "", LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS |
                   WS_VSCROLL | WS_TABSTOP, 0,36,308,508,140,ID_LIST);
    SendMessageA(list, LB_SETITEMHEIGHT, 0, 34);

    label("Selected product",592,202,330,25,bold_font);
    detail = control("EDIT","",ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | WS_VSCROLL,0,592,234,332,72,0);
    label("Quantity to add or remove",592,313,332,20,font);
    amount = edit(592,334,332,10);
    button("+ Stock in",592,374,160,ID_IN);
    button("- Stock out",764,374,160,ID_OUT);

    label("Recent stock changes",36,486,340,24,bold_font);
    button("Undo last update",389,483,155,ID_UNDO);
    history = control("EDIT","",ES_MULTILINE | ES_READONLY | WS_VSCROLL,0,36,523,508,80,0);

    label("Add a product",592,439,332,24,bold_font);
    label("Product ID",592,466,150,20,font);
    label("Initial stock",764,466,160,20,font);
    id_box = edit(592,487,160,10);
    qty_box = edit(764,487,160,10);
    label("Product name",592,521,332,20,font);
    name_box = edit(592,542,332,NAME_SIZE-1);
    button("+ Add product",592,578,332,ID_ADD);
    status = label("Ready",20,624,920,25,font);
}
static LRESULT CALLBACK procedure(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_CREATE) { window = hwnd; layout(); return 0; }
    if (msg == WM_ERASEBKGND) { paint_background((HDC)wp); return 1; }
    if (msg == WM_MEASUREITEM) {
        MEASUREITEMSTRUCT *m = (MEASUREITEMSTRUCT *)lp;
        if (m->CtlID == ID_LIST) { m->itemHeight = 34; return TRUE; }
    }
    if (msg == WM_DRAWITEM) { draw_control((const DRAWITEMSTRUCT *)lp); return TRUE; }
    if (msg == WM_CTLCOLORSTATIC || msg == WM_CTLCOLOREDIT || msg == WM_CTLCOLORLISTBOX) {
        HDC dc = (HDC)wp;
        HWND child = (HWND)lp;
        HBRUSH brush = white_brush;
        COLORREF bg = WHITE, fg = INK;
        if (child == heading || child == subtitle) { bg = NAVY; fg = WHITE; brush = navy_brush; }
        else if (child == status) { bg = BG; fg = MUTED; brush = bg_brush; }
        else if (child == low_count) fg = RED;
        SetTextColor(dc, fg);
        SetBkColor(dc, bg);
        return (LRESULT)brush;
    }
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
    RECT rect = {0, 0, 960, 656};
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
    DeleteObject(bold_font);
    DeleteObject(title_font);
    DeleteObject(metric_font);
    DeleteObject(bg_brush);
    DeleteObject(white_brush);
    DeleteObject(navy_brush);
    return result < 0 ? 1 : (int)event.wParam;
}
