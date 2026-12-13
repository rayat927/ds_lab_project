/* Minimal Win64 declarations for cross-building without the Windows SDK.
   The regular Windows build uses the real SDK header instead. */
#ifndef PORTAL_WIN64_H
#define PORTAL_WIN64_H
#include <stddef.h>
#define WINAPI __stdcall
#define CALLBACK __stdcall
#define IMPORT __declspec(dllimport)
typedef void *HANDLE;
typedef HANDLE HWND,HINSTANCE,HMENU,HFONT,HBRUSH,HCURSOR,HICON,HGDIOBJ,HMODULE;
typedef unsigned long DWORD;
typedef unsigned int UINT;
typedef int BOOL;
typedef unsigned long long WPARAM;
typedef long long LPARAM,LRESULT,INT_PTR;
typedef char *LPSTR;
typedef const char *LPCSTR;
typedef unsigned short ATOM,WORD;
typedef unsigned char BYTE;
typedef struct {long x,y;} POINT;
typedef struct {long left,top,right,bottom;} RECT;
typedef struct {HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; DWORD lPrivate;} MSG;
typedef LRESULT (CALLBACK *WNDPROC)(HWND,UINT,WPARAM,LPARAM);
typedef struct {UINT style; WNDPROC lpfnWndProc; int cbClsExtra,cbWndExtra; HINSTANCE hInstance; HICON hIcon; HCURSOR hCursor; HBRUSH hbrBackground; LPCSTR lpszMenuName,lpszClassName;} WNDCLASSA;
#define TRUE 1
#define FALSE 0
#define MAX_PATH 260
#define INVALID_FILE_ATTRIBUTES ((DWORD)-1)
#define ERROR_FILE_NOT_FOUND 2
#define ERROR_PATH_NOT_FOUND 3
#define MOVEFILE_REPLACE_EXISTING 1
#define MOVEFILE_WRITE_THROUGH 8
#define WS_CHILD 0x40000000L
#define WS_VISIBLE 0x10000000L
#define WS_TABSTOP 0x00010000L
#define WS_VSCROLL 0x00200000L
#define WS_HSCROLL 0x00100000L
#define WS_EX_CLIENTEDGE 0x00000200L
#define WS_EX_CONTROLPARENT 0x00010000L
#define WS_OVERLAPPED 0
#define WS_CAPTION 0x00C00000L
#define WS_SYSMENU 0x00080000L
#define WS_MINIMIZEBOX 0x00020000L
#define CW_USEDEFAULT ((int)0x80000000)
#define SW_SHOWDEFAULT 10
#define ES_AUTOHSCROLL 0x0080
#define ES_MULTILINE 0x0004
#define ES_READONLY 0x0800
#define ES_AUTOVSCROLL 0x0040
#define BS_PUSHBUTTON 0
#define CBS_DROPDOWNLIST 3
#define CBS_SORT 0x0100
#define LBS_NOTIFY 1
#define LBS_NOINTEGRALHEIGHT 0x0100
#define SS_LEFT 0
#define SS_ETCHEDHORZ 0x10
#define WM_CREATE 1
#define WM_DESTROY 2
#define WM_CLOSE 0x10
#define WM_SETFONT 0x30
#define WM_COMMAND 0x111
#define EM_SETLIMITTEXT 0xC5
#define CB_GETCURSEL 0x147
#define CB_GETITEMDATA 0x150
#define CB_SETITEMDATA 0x151
#define CB_RESETCONTENT 0x14B
#define CB_ADDSTRING 0x143
#define CB_GETCOUNT 0x146
#define CB_SETCURSEL 0x14E
#define LB_GETCURSEL 0x188
#define LB_GETITEMDATA 0x199
#define LB_SETITEMDATA 0x19A
#define LB_RESETCONTENT 0x184
#define LB_ADDSTRING 0x180
#define LB_SETCURSEL 0x186
#define LB_SETHORIZONTALEXTENT 0x194
#define CBN_SELCHANGE 1
#define LBN_SELCHANGE 1
#define BN_CLICKED 0
#define MB_OK 0
#define MB_ICONWARNING 0x30
#define MB_ICONERROR 0x10
#define MB_YESNO 4
#define IDYES 6
#define FW_NORMAL 400
#define FW_SEMIBOLD 600
#define DEFAULT_CHARSET 1
#define OUT_DEFAULT_PRECIS 0
#define CLIP_DEFAULT_PRECIS 0
#define CLEARTYPE_QUALITY 5
#define DEFAULT_PITCH 0
#define FF_DONTCARE 0
#define COLOR_WINDOW 5
#define IDC_ARROW ((LPCSTR)(unsigned long long)32512)
#define LOWORD(x) ((WORD)((unsigned long long)(x)&0xffff))
#define HIWORD(x) ((WORD)(((unsigned long long)(x)>>16)&0xffff))
IMPORT HMODULE WINAPI GetModuleHandleA(LPCSTR);
IMPORT DWORD WINAPI GetModuleFileNameA(HMODULE,LPSTR,DWORD);
IMPORT DWORD WINAPI GetFileAttributesA(LPCSTR);
IMPORT DWORD WINAPI GetLastError(void);
IMPORT BOOL WINAPI MoveFileExA(LPCSTR,LPCSTR,DWORD);
IMPORT void WINAPI ExitProcess(UINT);
IMPORT HWND WINAPI CreateWindowExA(DWORD,LPCSTR,LPCSTR,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,void*);
IMPORT LRESULT WINAPI SendMessageA(HWND,UINT,WPARAM,LPARAM);
IMPORT BOOL WINAPI SetWindowTextA(HWND,LPCSTR);
IMPORT int WINAPI GetWindowTextA(HWND,LPSTR,int);
IMPORT BOOL WINAPI MessageBeep(UINT);
IMPORT int WINAPI MessageBoxA(HWND,LPCSTR,LPCSTR,UINT);
IMPORT HFONT WINAPI CreateFontA(int,int,int,int,int,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,LPCSTR);
IMPORT BOOL WINAPI DeleteObject(HGDIOBJ);
IMPORT BOOL WINAPI DestroyWindow(HWND);
IMPORT void WINAPI PostQuitMessage(int);
IMPORT LRESULT WINAPI DefWindowProcA(HWND,UINT,WPARAM,LPARAM);
IMPORT HCURSOR WINAPI LoadCursorA(HINSTANCE,LPCSTR);
IMPORT ATOM WINAPI RegisterClassA(const WNDCLASSA*);
IMPORT BOOL WINAPI AdjustWindowRect(RECT*,DWORD,BOOL);
IMPORT BOOL WINAPI ShowWindow(HWND,int);
IMPORT BOOL WINAPI UpdateWindow(HWND);
IMPORT BOOL WINAPI GetMessageA(MSG*,HWND,UINT,UINT);
IMPORT BOOL WINAPI IsDialogMessageA(HWND,MSG*);
IMPORT BOOL WINAPI TranslateMessage(const MSG*);
IMPORT LRESULT WINAPI DispatchMessageA(const MSG*);
/* Additional native GDI declarations used by the dashboard. */
typedef HANDLE HDC;
typedef DWORD COLORREF;
#define RGB(r,g,b) ((COLORREF)(((BYTE)(r))|((DWORD)((BYTE)(g))<<8)|((DWORD)((BYTE)(b))<<16)))
#define WS_BORDER 0x00800000L
#define BS_OWNERDRAW 0x0000000BL
#define LBS_OWNERDRAWFIXED 0x0010
#define LBS_HASSTRINGS 0x0040
#define LB_SETITEMHEIGHT 0x01A0
#define WM_ERASEBKGND 0x0014
#define WM_DRAWITEM 0x002B
#define WM_MEASUREITEM 0x002C
#define WM_CTLCOLOREDIT 0x0133
#define WM_CTLCOLORLISTBOX 0x0134
#define WM_CTLCOLORSTATIC 0x0138
#define ODT_LISTBOX 2
#define ODT_BUTTON 4
#define ODS_SELECTED 0x0001
#define ODS_FOCUS 0x0010
#define TRANSPARENT 1
#define DT_LEFT 0
#define DT_CENTER 1
#define DT_VCENTER 4
#define DT_SINGLELINE 0x0020
#define DT_NOPREFIX 0x0800
#define DT_END_ELLIPSIS 0x8000
typedef struct {UINT CtlType,CtlID,itemID,itemWidth,itemHeight; unsigned long long itemData;} MEASUREITEMSTRUCT;
typedef struct {UINT CtlType,CtlID,itemID,itemAction,itemState; HWND hwndItem; HDC hDC; RECT rcItem; unsigned long long itemData;} DRAWITEMSTRUCT;
IMPORT HBRUSH WINAPI CreateSolidBrush(COLORREF);
IMPORT HGDIOBJ WINAPI SelectObject(HDC,HGDIOBJ);
IMPORT COLORREF WINAPI SetTextColor(HDC,COLORREF);
IMPORT COLORREF WINAPI SetBkColor(HDC,COLORREF);
IMPORT int WINAPI SetBkMode(HDC,int);
IMPORT int WINAPI FillRect(HDC,const RECT*,HBRUSH);
IMPORT int WINAPI FrameRect(HDC,const RECT*,HBRUSH);
IMPORT BOOL WINAPI GetClientRect(HWND,RECT*);
IMPORT int WINAPI DrawTextA(HDC,LPCSTR,int,RECT*,UINT);
IMPORT BOOL WINAPI DrawFocusRect(HDC,const RECT*);
IMPORT BOOL WINAPI InvalidateRect(HWND,const RECT*,BOOL);
#endif
