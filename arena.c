#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arena.h"

struct Arena {
    void *base;
    size_t offset;
    size_t capacity;
};

arena_t arena = {0};

void arena_init()
{
    arena.base = malloc(ARENA_CAPACITY);
    if (arena.base == NULL) {
        fprintf(stderr, "[FATAL] Arena cannot allocate memory\n");
        exit(1);
    }
    arena_reset();
}

void *arena_alloc(size_t size)
{
    if (arena.offset + size >= arena.capacity) {
        fprintf(stderr, "[WARN] Arena out of memory\n");
        return NULL;
    }

    void *result = arena.base + arena.offset;
    arena.offset += size;
    return result;
}

void arena_reset()
{
    arena.offset   = 0;
    arena.capacity = ARENA_CAPACITY;
}

void arena_free()
{
    free(arena.base);
    memset(&arena, 0, sizeof(arena_t));
}
