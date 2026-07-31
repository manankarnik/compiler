#ifndef UTILS_H
#define UTILS_H

#define DA_INITIAL_CAPACITY 16

#define da_init(l)                                                      \
    do {                                                                \
        (l)->count    = 0;                                              \
        (l)->capacity = DA_INITIAL_CAPACITY;                            \
        (l)->items    = malloc((l)->capacity * sizeof((l)->items[0]));  \
    } while (0)

#define da_push(l, x)                                               \
    do {                                                            \
        if ((l)->count == (l)->capacity) {                          \
            (l)->capacity *= 2;                                     \
            (l)->items =                                            \
                realloc((l)->items, (l)->capacity * sizeof((x)));   \
        }                                                           \
        (l)->items[(l)->count++] = (x);                             \
    } while (0)

#define da_free(l)                              \
    do {                                        \
        free((l)->items);                       \
        (l)->items = NULL;                      \
        (l)->count = 0;                         \
        (l)->capacity = 0;                      \
    } while (0)

#define da_first(l) ((l)->items[0])
#define da_last(l)  ((l)->items[(l)->count - 1])
#define da_pop(l)   ((l)->items[--(l)->count])

#define str_concat(s, cstr)                             \
    do {                                                \
        char *cur = (cstr);                             \
        while (*(cur) != '\0') str_push((s), *(cur)++); \
    } while (0)

#define str_to_cstr(s, cstr)                                    \
    do {                                                        \
        (cstr) = arena_alloc(((s)->count + 1) * sizeof(char));  \
        memcpy((cstr), (s)->items, (s)->count * sizeof(char));  \
        (cstr)[(s)->count] = '\0';                              \
    } while (0)

#define str_init(s)    da_init((s))
#define str_free(s)    da_free((s))
#define str_first(s)   da_first((s))
#define str_last(s)    da_last((s))
#define str_push(s, c) da_push((s), (c))
#define str_pop(s)     da_pop((s))

typedef struct {
    void *base;
    size_t offset;
    size_t capacity;
} arena_t;

typedef struct {
    char *items;
    size_t count;
    size_t capacity;
} str_t;

void utils_init();
void utils_free();

void arena_init();
void *arena_alloc(size_t size);
void arena_reset();
void arena_destroy();

void *read_file(char *path, off_t *file_size);

#ifdef UTILS_IMPLEMENTATION

#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define ARENA_CAPACITY (100*1024)

arena_t arena = {0};

void utils_init()
{
    arena_init();
}

void utils_free()
{
    arena_destroy();
}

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

void arena_destroy()
{
    free(arena.base);
    memset(&arena, 0, sizeof(arena_t));
}

void *read_file(char *path, off_t *file_size)
{
    int fd = open(path, O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "[ERROR] Cannot open file %s: %s\n", path, strerror(errno));
        return 0;
    }

    struct stat statbuf;
    fstat(fd, &statbuf);

    void *data = arena_alloc(statbuf.st_size);

    long done = 0;
    while (done < statbuf.st_size) {
        done += read(fd, data + done, statbuf.st_size - done);
    }

    *file_size = statbuf.st_size;
    return data;
}

#endif // UTILS_IMPLEMENTATION
#endif // UTILS_H
