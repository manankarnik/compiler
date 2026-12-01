#include <stdio.h>
#include <stdlib.h>

#include "arena.h"
#include "da.h"
#include "parser.h"

static void print_ast_rec(node_t *node)
{
    if (node->first_child != NULL) printf("(");
    if (node != NULL && node->type == OPERATOR) printf("%c ", node->value.operator);
    else if (node != NULL && node->type == NUMBER) printf("%d", node->value.number);
    if (node->next != NULL) putchar(' ');

    node_t *child = node->first_child;
    while (child != NULL) {
        print_ast_rec(child);
        child = child->next;
    }
    if (node->first_child != NULL) printf(")");
}

void print_ast(ast_t ast)
{
    for (size_t i = 0; i < ast.count; ++i) {
        print_ast_rec(ast.items[i]);
        putchar('\n');
    }
}

static node_t *alloc_node()
{
    node_t *node = arena_alloc(sizeof(node_t));
    node->type = (token_type_t){0};
    node->value = (token_value_t){0};
    node->first_child = NULL;
    node->next = NULL;
    return node;
}

static void parse_expr(tokens_t *tokens, size_t start, size_t end, node_t *current)
{
    if (start != end) {
        // Operator cannot be the first or the last token in an expression.
        if (tokens->items[start].type == OPERATOR) {
            fprintf(stderr, "[ERROR] No LHS for operator %c\n", tokens->items[start].value.operator);
            exit(1);
        }
        if (tokens->items[end - 1].type == OPERATOR) {
            fprintf(stderr, "[ERROR] No RHS for operator %c\n", tokens->items[end - 1].value.operator);
            exit(1);
        }

        for (size_t i = start + 1; i < end - 1; ++i) {
            if (tokens->items[i].type == OPERATOR) {
                current->type = OPERATOR;
                current->value = tokens->items[i].value;
                current->first_child = alloc_node();
                current->first_child->next = alloc_node();
                parse_expr(tokens, start, i - 1, current->first_child);
                parse_expr(tokens, i + 1, end, current->first_child->next);
                return;
            }
        }
    }

    // Base case: We have a single token.
    if (tokens->items[start].type == NUMBER) {
        current->type = NUMBER;
        current->value = (token_value_t){.number = tokens->items[start].value.number};
        return;
    }
}

void parse(tokens_t *tokens, ast_t *ast)
{
    size_t start = 0;
    int found = 0;
    for (size_t i = 0; i < tokens->count; ++i) {
        if (tokens->items[i].type == SEMICOLON) {
            found = 1;
            node_t *node = alloc_node();
            da_push(ast, node);
            parse_expr(tokens, start, i, ast->items[ast->count - 1]);
            start = i + 1;
        }
    }

    if (!found) fprintf(stderr, "[ERROR] Expected ';' at the end of expression\n");
}
