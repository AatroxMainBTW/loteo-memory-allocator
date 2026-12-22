#include <stdint.h>
#include <string.h>
#include "loteo.h"

int main(void)
{
    printf("Loteo v0.0.1\n");
    if (loteo_init() == -1)
    {
        return 1;
    }
    uint8_t *a = loteo_alloc(13);
    memset(a, 0xAA, 13);
    uint8_t *b = loteo_realloc(a, 15);
    for (int i = 0; i <= 12; i++)
    {
        printf("a[%d]: %04X\n", i, a[i]);
    }
    for (int i = 0; i <= 14; i++)
    {
        printf("b[%d]: %04X\n", i, b[i]);
    }
    uint8_t *c = loteo_realloc(b, 100);
    for (int i = 0; i <= 99; i++)
    {
        printf("c[%d]: %04X\n", i, c[i]);
    }
    loteo_dump("After");
    return 0;
}
