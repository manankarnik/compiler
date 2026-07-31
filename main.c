#include <stdio.h>

#define UTILS_IMPLEMENTATION
#include "utils.h"

typedef struct {
    int *items;
    size_t count;
    size_t capacity;
} numbers_t;

int main(int argc, char *argv[])
{
    if (argc == 1) {
        fprintf(stderr, "Usage: ./main <program>\n");
        return 1;
    }

    utils_init();

    numbers_t l = {0};
    da_init(&l);
    for (size_t i = 0; i < 100; ++i) da_push(&l, i);
    printf("First: %d\n", da_first(&l));
    printf("Last: %d\n", da_last(&l));
    for (size_t i = 0; i < 50; ++i) printf("Popped %d\n", da_pop(&l));
    for (size_t i = 0; i < l.count; ++i) printf("l[%zu] = %d\n", i, l.items[i]);
    printf("First: %d\n", da_first(&l));
    printf("Last: %d\n", da_last(&l));
    da_free(&l);

    off_t file_size;
    void *data = read_file(argv[1], &file_size);
    if (data == NULL) return 1;
    printf("file_size = %lu\n", file_size);

    for (long i = 0; i < file_size; ++i) {
        printf("%c", ((char*)data)[i]);
    }
    printf("\n");

    utils_free();
    return 0;
}
