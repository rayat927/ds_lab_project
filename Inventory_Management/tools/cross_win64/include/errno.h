__declspec(dllimport) int *_errno(void);
#define errno (*_errno())
#define ERANGE 34
