#include <string.h>
#include "test_helper.h"
#include "../src/loteo.h"

static int count_wrong(const uint8_t *ptr, uint8_t expected, size_t count);

static int count_wrong(const uint8_t *ptr, uint8_t expected, size_t count)
{
    int errors = 0;
    for (size_t i = 0; i < count; i++)
    {
        if (ptr[i] != expected)
        {
            errors++;
        }
    }

    return errors;
}

int test_alloc(void)
{
    uint8_t *a = loteo_alloc(13);
    uint8_t *b = loteo_alloc(20);
    if (a == NULL || b == NULL)
    {
        return 0;
    }

    memset(a, 0xAA, 13);
    memset(b, 0xBB, 20);
    int errors = count_wrong(a, 0xAA, 13) + count_wrong(b, 0xBB, 20);
    loteo_free(a);
    loteo_free(b);
    return errors == 0;
}

int test_reuse(void)
{
    uint8_t *a = loteo_alloc(13);
    loteo_free(a);
    uint8_t *b = loteo_alloc(10);
    int reused = (a != NULL && a == b);
    loteo_free(b);
    return reused;
}

int test_merge(void)
{
    uint8_t *a = loteo_alloc(16);
    uint8_t *b = loteo_alloc(16);
    uint8_t *c = loteo_alloc(16);
    loteo_free(a);
    loteo_free(b);
    loteo_free(c);
    uint8_t *d = loteo_alloc(80);

    int merged = (a != NULL) && d == a;
    loteo_free(d);
    return merged;
}

int test_calloc(void)
{
    uint8_t *a = loteo_alloc(40);
    if (a == NULL)
    {
        return 0;
    }
    memset(a, 0xAA, 40);
    loteo_free(a);
    uint8_t *b = loteo_calloc(10, 4);
    if (b == NULL)
    {
        return 0;
    }
    int errors = count_wrong(b, 0, 40);
    loteo_free(b);
    return errors == 0;
}

int test_realloc(void)
{
    uint8_t *a = loteo_alloc(16);
    memset(a, 0xAA, 16);
    uint8_t *wall = loteo_alloc(16);

    uint8_t *b = loteo_realloc(a, 100);
    if (b == NULL)
    {
        return 0;
    }
    int errors = count_wrong(b, 0xAA, 16);
    loteo_free(b);
    loteo_free(wall);
    return errors == 0;
}