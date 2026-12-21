# Loteo

A memory allocator written from scratch in C, to learn how `malloc` and `free` really work.

"Loteo" is Spanish for dividing land into lots, which is what an allocator does with memory.

## Status

Loteo is currently a bump allocator: it reserves a 1 MB arena with `mmap` and hands out 16-byte aligned blocks from it, one after another. Memory can't be freed yet.

## Roadmap

- [x] Bump allocator with 16-byte alignment
- [ ] Block headers and `loteo_free`
- [ ] Reuse free blocks (first-fit) and split them
- [ ] Merge neighbouring free blocks
- [ ] Explicit free list
- [ ] `calloc` and `realloc`

## Build

    cmake -S . -B build
    cmake --build build
    ./build/loteo_c
