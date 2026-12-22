#include "loteo.h"
#include "test_helper.h"
int main(void)
{
    printf("Loteo TESTS\n");
    if (loteo_init() == -1)
    {
        return 1;
    }
    printf("%s  Alloc\n", test_alloc() ? "OK  " : "FAIL");
    printf("%s  Reuse\n", test_reuse() ? "OK  " : "FAIL");
    printf("%s  Merge\n", test_merge() ? "OK  " : "FAIL");
    printf("%s  Calloc\n", test_calloc() ? "OK  " : "FAIL");
    printf("%s  Realloc\n", test_realloc() ? "OK  " : "FAIL");

    return 0;
}
