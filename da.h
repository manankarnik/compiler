#ifndef DA_H_
#define DA_H_

#include <stddef.h>
#include <stdlib.h>

#define DA_INITIAL_CAPACITY 16

#define da_init(l)                                                     \
    do {                                                               \
        (l)->count    = 0;                                             \
        (l)->capacity = DA_INITIAL_CAPACITY;                           \
        (l)->items    = malloc((l)->capacity * sizeof((l)->items[0])); \
    } while (0)

#define da_push(l, x)                                                      \
    do {                                                                   \
        if ((l)->count == (l)->capacity) {                                 \
            (l)->capacity *= 2;                                            \
            (l)->items = realloc((l)->items, (l)->capacity * sizeof((x))); \
        }                                                                  \
        (l)->items[(l)->count++] = (x);                                    \
    } while (0)

#define da_free(l)         \
    do {                   \
        free((l)->items);  \
        (l)->items = NULL; \
        (l)->count = 0;    \
        (l)->capacity = 0; \
    } while (0)

#define da_first(l) ((l)->items[0])
#define da_last(l)  ((l)->items[(l)->count - 1])
#define da_pop(l)   ((l)->items[--(l)->count])

#define str_concat(s, cstr)                             \
    do {                                                \
        char *cur = (cstr);                             \
        while (*(cur) != '\0') str_push((s), *(cur)++); \
    } while (0)

#define str_to_cstr(s, cstr)                                   \
    do {                                                       \
        (cstr) = arena_alloc(((s)->count + 1) * sizeof(char)); \
        memcpy((cstr), (s)->items, (s)->count * sizeof(char)); \
        (cstr)[(s)->count] = '\0';                             \
    } while (0)

#define str_init(s)    da_init((s))
#define str_free(s)    da_free((s))
#define str_first(s)   da_first((s))
#define str_last(s)    da_last((s))
#define str_push(s, c) da_push((s), (c))
#define str_pop(s)     da_pop((s))

typedef struct {
    char   *items;
    size_t count;
    size_t capacity;
} str_t;

#endif // DA_H_
