#include <stdio.h>
#include <string.h>
#include <errno.h>

#define UTILS_IMPLEMENTATION
#include "utils.h"

int main(int argc, char *argv[])
{
    if (argc == 1) {
        fprintf(stderr, "Usage: ./main <program>\n");
        return 1;
    }

    utils_init();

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
