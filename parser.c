#include <stdio.h>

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

// FIXME: Does not terminate on >= 4 operands in a single expression.
static void parse_expr(tokens_t *tokens, size_t start, size_t end, node_t *current)
{
    int found = 0;
    for (size_t i = start; i < end; ++i) {
        if (tokens->items[i].type == OPERATOR) {
            current->type = OPERATOR;
            current->value = tokens->items[i].value;
            current->first_child = alloc_node();
            current->first_child->next = alloc_node();
            parse_expr(tokens, start, i - 1, current->first_child);
            parse_expr(tokens, i + 1, end, current->first_child->next);
            found = 1;
            break;
        }
    }

    if (!found && tokens->items[start].type == NUMBER) {
        current->type = NUMBER;
        current->value = (token_value_t){.number = tokens->items[start].value.number};
    }
}

void parse(tokens_t *tokens, ast_t *ast)
{
    size_t start = 0;
    for (size_t i = 0; i < tokens->count; ++i) {
        if (tokens->items[i].type == SEMICOLON) {
            node_t *node = alloc_node();
            da_push(ast, node);
            parse_expr(tokens, start, i, ast->items[ast->count - 1]);
            start = i + 1;
        }
    }
}
