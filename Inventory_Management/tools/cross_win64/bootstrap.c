/* Optional SDK-free x64 build: entry point and bounded CRT formatting. */
#include <windows.h>
#include <stdio.h>
__declspec(dllimport) int _vsnprintf(char *, size_t, const char *, va_list);
__declspec(dllimport) int _vscprintf(const char *, va_list);
int vsnprintf(char *out,size_t cap,const char *fmt,va_list args) {
    int n; va_list copy; va_copy(copy,args);
    n=_vscprintf(fmt,copy); va_end(copy);
    if(cap) { _vsnprintf(out,cap,fmt,args); out[cap-1]=0; }
    return n;
}
int snprintf(char *out,size_t cap,const char *fmt,...) {
    int n; va_list args; va_start(args,fmt); n=vsnprintf(out,cap,fmt,args); va_end(args);return n;
}
int WINAPI WinMain(HINSTANCE,HINSTANCE,LPSTR,int);
void mainCRTStartup(void) {ExitProcess((UINT)WinMain(GetModuleHandleA(NULL),NULL,NULL,SW_SHOWDEFAULT));}
