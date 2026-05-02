//#include "utils.h"
#include "includes.h"
Utils::Utils()
{
}
void memcpy_reverse (void *dst, const void *src, uint32 n)
{
    char *d = (char*)dst;
    // char *d = static_cast<char*>(dst);
    const char *s = (const char*)src;
    // const char *s = static_cast<const char*>(src);
    for(uint32 i = 0; i < n; i++)
    {
        d[n - 1 - i] = s[i];
    }
}
void Utils::memcpy_reverse (void *dst, const void *src, uint32 n)
{
    char *d = (char*)dst;
    // char *d = static_cast<char*>(dst);
    const char *s = (const char*)src;
    // const char *s = static_cast<const char*>(src);
    for(uint32 i = 0; i < n; i++)
    {
        d[n - 1 - i] = s[i];
    }
}
