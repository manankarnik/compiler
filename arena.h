#ifndef ARENA_H_
#define ARENA_H_

#include <stddef.h>

#define ARENA_CAPACITY (100*1024)

typedef struct Arena arena_t;

void arena_init(void);
void *arena_alloc(size_t size);
void arena_reset(void);
void arena_free(void);

#endif // ARENA_H_
