#include <stddef.h>
__declspec(dllimport) void *malloc(size_t), *calloc(size_t,size_t);
__declspec(dllimport) void free(void*);
__declspec(dllimport) long strtol(const char*,char**,int);
