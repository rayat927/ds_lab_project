#ifndef PORTAL_STDIO_H
#define PORTAL_STDIO_H
#include <stddef.h>
#include <stdarg.h>
typedef struct _iobuf FILE;
__declspec(dllimport) FILE *fopen(const char*,const char*);
__declspec(dllimport) int fclose(FILE*), ferror(FILE*), fprintf(FILE*,const char*,...), fputc(int,FILE*), remove(const char*);
__declspec(dllimport) char *fgets(char*,int,FILE*);
int snprintf(char*,size_t,const char*,...);
int vsnprintf(char*,size_t,const char*,va_list);
#endif
