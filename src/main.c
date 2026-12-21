#include <stdio.h>
#include <sys/mman.h>
#include <stdint.h>
#define ARENA_SIZE (1024 * 1024) // 1 MB

static uint8_t *start = 0; // address
static size_t used = 0;    // size
int loteo_init(void);
void *loteo_alloc(size_t size);

int main(void)
{
    printf("Loteo v0.0.1\n");
    if (loteo_init() == -1)
    {
        return 1;
    }
    loteo_alloc(13);
    loteo_alloc(20);
    loteo_alloc(16);
    // loteo_alloc((2 * (1024 * 1024))); dont pass
    return 0;
}

int loteo_init(void)
{
    /*
   mmap(void *addr, size_t len, int prot, int flags, int fd, off_t offset);
       addr : NULL we let the os decide
       len : size of the arena
       prot : if page would be readable or writable
       flags : MAP_ANON: where does the memory come from? Not from a file, just fresh memory filled with zeros.
               MAP_PRIVATE: who sees my changes? Only my process. The alternative is MAP_SHARED, for sharing with other processes.
       fd : if there is no file -1
       offset : O if there is no file to start from

   */
    void *ret = mmap(NULL, ARENA_SIZE, (PROT_READ | PROT_WRITE), (MAP_ANON | MAP_PRIVATE), -1, 0);
    if (ret == MAP_FAILED)
    {
        perror("mmap failed");
        return -1;
    }
    else
    {
        start = ret;
        used = 0;
        printf("The start of the Arena is %p\n", start);
    }
    return 0;
}

void *loteo_alloc(size_t size)
{
    if (size <= (ARENA_SIZE - used))
    {

        size = (size + 15) / 16 * 16;
        uint8_t *spot = start + used;
        used = used + size;
        printf("Allocated at: %p\n", spot);
        printf("The size that was used is %zu\n", used);
        return spot;
    }
    else
    {
        fprintf(stderr, "Cant allocate memory full\n");
        return NULL;
    }
}