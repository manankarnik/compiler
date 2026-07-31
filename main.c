#include <stdio.h>

#define UTILS_IMPLEMENTATION
#include "utils.h"

int main(int argc, char **argv)
{
    if (argc == 1) {
        fprintf(stderr, "Usage: ./main <program>\n");
        return 1;
    }

    utils_init();

    str_t str = {0};
    str_init(&str);

    str_concat(&str, "Hello");
    str_push(&str, ' ');
    str_push(&str, 'w');
    str_push(&str, 'o');
    str_push(&str, 'r');
    str_push(&str, 'l');
    str_push(&str, 'd');

    printf("First: %c\n", str_first(&str));
    printf("Last: %c\n", str_last(&str));

    char *cstr = NULL;
    str_to_cstr(&str, cstr);
    printf("%s\n", cstr);
    for (size_t i = 0; i < 6; ++i) str_pop(&str);
    str_to_cstr(&str, cstr);
    printf("%s\n", cstr);

    str_free(&str);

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
