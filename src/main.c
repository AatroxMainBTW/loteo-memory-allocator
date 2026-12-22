#include <stdio.h>
#include <sys/mman.h>
#include <stdint.h>
#include <string.h>
#define ARENA_SIZE (1024 * 1024) // 1 MB

typedef struct
{
    size_t size;
    int free;
} header_t;

static uint8_t *start = 0; // address
static size_t used = 0;    // size

int loteo_init(void);
void *loteo_alloc(size_t size);
void loteo_free(void *ptr);
void loteo_dump(const char *title);
void loteo_merge();
void *loteo_calloc(size_t count, size_t size);
void *loteo_realloc(void *ptr, size_t newSize);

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
    if (size == 0)
    {
        fprintf(stderr, "Cant allocate memory on a 0 size\n");
        return NULL;
    }
    if (size > ARENA_SIZE)
    {
        fprintf(stderr, "Size is bigger than the arena\n");
        return NULL;
    }
    header_t *header;
    size_t rounded_size = (size + 15) / 16 * 16;
    size = rounded_size + sizeof(header_t);
    size_t offset = 0;
    while (offset < used)
    {
        header_t *nextHeader = (header_t *)(start + offset);
        size_t headerSize = (nextHeader->size);
        if ((nextHeader->free == 1) && headerSize >= rounded_size)
        {
            if (headerSize >= (rounded_size + sizeof(header_t) + 16))
            {
                header_t *newHeader = (header_t *)(start + offset + sizeof(header_t) + rounded_size);
                newHeader->size = headerSize - rounded_size - sizeof(header_t);
                newHeader->free = 1;
                nextHeader->size = rounded_size;
            }
            nextHeader->free = 0;
            return (start + offset + sizeof(header_t));
        }
        offset = offset + nextHeader->size + sizeof(header_t);
    }

    if (size <= (ARENA_SIZE - used))
    {
        header = (header_t *)(start + used);
        header->size = rounded_size;
        header->free = 0;
        uint8_t *spot = start + used + sizeof(header_t);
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

void *loteo_calloc(size_t count, size_t size)
{
    if (count != 0 && size > SIZE_MAX / count)
    {
        return NULL;
    }
    size_t total = count * size;
    void *ptr = loteo_alloc(total);
    if (ptr == NULL)
    {
        return NULL;
    }
    memset(ptr, 0x00, total);
    return ptr;
}

void *loteo_realloc(void *ptr, size_t newSize)
{
    if (newSize == 0)
    {
        return NULL;
    }
    if (ptr == NULL)
    {
        return loteo_alloc(newSize);
    }
    header_t *header = (header_t *)((uint8_t *)ptr - sizeof(header_t));
    if (header->size >= newSize)
    {
        return ptr;
    }
    void *newPtr = loteo_alloc(newSize);
    if (newPtr == NULL)
    {
        return NULL;
    }
    memcpy(newPtr, ptr, header->size);
    loteo_free(ptr);
    return newPtr;
}

void loteo_free(void *ptr)
{
    if (ptr == NULL)
    {
        fprintf(stderr, "Can't free NULL space\n");
        return;
    }

    header_t *header = (header_t *)((uint8_t *)ptr - sizeof(header_t));
    header->free = 1;
    loteo_merge();
    printf("space freed prefectly : %d\n", header->free);
}

void loteo_merge()
{
    size_t offset = 0, nextOffset = 0;

    while (offset < used)
    {
        header_t *header = (header_t *)(start + offset);

        nextOffset = offset + header->size + sizeof(header_t);
        if (nextOffset < used)
        {
            header_t *nextHeader = (header_t *)(start + nextOffset);
            if (header->free == 1 && nextHeader->free == 1)
            {
                header->size = header->size + sizeof(header_t) + nextHeader->size;
                continue;
            }
        }

        offset = nextOffset;
    }
}

void loteo_dump(const char *title)
{
    size_t offset = 0;
    printf("--- %s (used %zu) ---\n", title, used);
    while (offset < used)
    {
        header_t *header = (header_t *)(start + offset);
        printf("  [%4zu]  size %4zu  %s\n", offset, header->size, header->free ? "free" : "used");
        // we add the size of the current chunk in the arena + the size of its header to get the next start of the next header
        offset = offset + header->size + sizeof(header_t);
    }
}