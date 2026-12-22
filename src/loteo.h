#pragma once
#include <stdio.h>

int loteo_init(void);
void *loteo_alloc(size_t size);
void loteo_free(void *ptr);
void loteo_dump(const char *title);
void *loteo_calloc(size_t count, size_t size);
void *loteo_realloc(void *ptr, size_t newSize);