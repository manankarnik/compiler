#ifndef PARSER_H_
#define PARSER_H_

#include "lexer.h"

typedef struct Node node_t;

struct Node {
    token_type_t  type;
    token_value_t value;
    node_t        *first_child;
    node_t        *next;
};

typedef struct AST {
    node_t **items;
    size_t count;
    size_t capacity;
} ast_t;

void parse(tokens_t *tokens, ast_t *ast);
void print_ast(ast_t ast);

#endif // PARSER_H_
