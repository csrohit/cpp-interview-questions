#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void* mymemcpy(void* const restrict dst, const void* const restrict src, size_t len)
{
    if (dst != NULL && src != NULL)
    {
        unsigned char*       d = dst;
        const unsigned char* s = src;

        for (size_t i = 0; i < len; i++)
        {
            *(d + i) = *(s + i);
        }
    }
    return dst;
}

int main(void)
{
    char abc[] = "Rohit";
    char str[10];

    mymemcpy(str, abc, sizeof(abc));
    printf("%s -> %s\n", abc, str);
    return 0;
}
