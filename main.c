#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "arena.h"
#include "da.h"
#include "lexer.h"
#include "parser.h"
#include "interpreter.h"

#define INPUT_SIZE 1024

char *read_file(char *path, off_t *file_size)
{
    int fd = open(path, O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "[ERROR] Cannot open file %s: %s\n", path, strerror(errno));
        return NULL;
    }

    struct stat statbuf;
    fstat(fd, &statbuf);

    char *data = arena_alloc(statbuf.st_size + 1);

    long done = 0;
    while (done < statbuf.st_size) done += read(fd, data + done, statbuf.st_size - done);
    *file_size = statbuf.st_size;
    data[*file_size] = '\0';
    return data;
}

void repl()
{
    printf("Interpreter REPL. Use `exit` or C-d to exit.\n> ");
    char buffer[INPUT_SIZE] = {0};
    while (fgets(buffer, INPUT_SIZE, stdin) != NULL) {
        if (strcmp(buffer, "exit") == 0) return;

        tokens_t *tokens = tokenize(buffer);

        ast_t ast = {0};
        da_init(&ast);
        parse(tokens, &ast);

        print_ast(ast);
        for (size_t i = 0; i < ast.count; ++i) {
            result_t *result = interpret(ast.items[i]);
            if (result->type == OK) printf("%d\n", result->value);
            else fprintf(stderr, "[ERROR] %s\n", result->message);
        }

        da_free(tokens);
        da_free(&ast);
        printf("> ");
    }
}

int main(int argc, char **argv)
{
    if (argc > 2) {
        fprintf(stderr, "Usage: ./main [program]\n");
        return 1;
    }
    arena_init();
    if (argc == 1) {
        repl();
        return 0;
    }

    off_t file_size;
    char *data = read_file(argv[1], &file_size);
    if (data == NULL) return 1;

    tokens_t *tokens = tokenize(data);
    ast_t ast = {0};
    da_init(&ast);
    parse(tokens, &ast);
    printf("\nAST: \n");
    print_ast(ast);

    printf("\nInterpreter: \n");
    for (size_t i = 0; i < ast.count; ++i) {
        result_t *result = interpret(ast.items[i]);
        if (result->type == OK) printf("%d\n", result->value);
        else fprintf(stderr, "[ERROR] %s\n", result->message);
    }

    da_free(tokens);
    da_free(&ast);
    arena_free();

    return 0;
}
