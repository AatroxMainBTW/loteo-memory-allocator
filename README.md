# Loteo

A memory allocator written from scratch in C, to learn how `malloc` and `free` really work.

"Loteo" is Spanish for dividing land into lots, which is what an allocator does with memory.

## Status

Loteo reserves a 1 MB arena with `mmap` and hands out 16-byte aligned blocks from it. Each block has a header with its size and whether it's free. `loteo_free` marks a block as free, but free blocks aren't reused yet.

## Roadmap

- [x] Bump allocator with 16-byte alignment
- [x] Block headers and `loteo_free`
- [ ] Reuse free blocks (first-fit) and split them
- [ ] Merge neighbouring free blocks
- [ ] Explicit free list
- [ ] `calloc` and `realloc`

## Build

    cmake -S . -B build
    cmake --build build
    ./build/loteo_c
