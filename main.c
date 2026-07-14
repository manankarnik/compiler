#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

#define UTILS_IMPLEMENTATION
#include "utils.h"

int main(int argc, char *argv[])
{
    if (argc == 1) {
        fprintf(stderr, "Usage: ./main <program>\n");
        return 1;
    }

    long file_size;
    void *data = read_file(argv[1], &file_size);
    if (data == NULL) {
        fprintf(stderr, "ERROR: Cannot open file %s: %s\n", argv[1], strerror(errno));
        return 1;
    }
    printf("file_size = %lu\n", file_size);

    for (long i = 0; i < file_size; ++i) {
        printf("%c", ((char*)data)[i]);
    }
    printf("\n");

    free(data);
    return 0;
}
