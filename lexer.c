#include <assert.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>

#include "lexer.h"
#include "arena.h"

static char next_char(char *str)
{
    if (*str == '\0') return '\0';
    return *(str + 1);
}

tokens_t *tokenize(char *source)
{
    tokens_t *tokens = arena_alloc(sizeof(tokens_t));
    da_init(tokens);

    while (*source != '\0') {
        token_t token = {0};

        if (isspace(*source)) {
            source++;
            continue;
        }

        if (*source >= '0' && *source <= '9') {
            size_t token_end = 1;
            char *cur = source;
            while (next_char(cur) >= '0' && next_char(cur) <= '9') {
                token_end++;
                cur++;
            }

            char number[token_end + 1];
            memcpy(&number, source, token_end * sizeof(char));
            number[token_end] = '\0';
            token.type = NUMBER;
            token.value = (token_value_t){.number = atoi(number)};
            da_push(tokens, token);
            source += token_end;
            continue;
        }

        switch (*source) {
        case ';': {
            token.type = SEMICOLON;
            da_push(tokens, token);
            break;
        }

        case '+': {
            token.type = OPERATOR;
            token.value = (token_value_t){.operator = '+'};
            da_push(tokens, token);
            break;
        }

        case '-': {
            token.type = OPERATOR;
            token.value = (token_value_t){.operator = '-'};
            da_push(tokens, token);
            break;
        }

        case '*': {
            token.type = OPERATOR;
            token.value = (token_value_t){.operator = '*'};
            da_push(tokens, token);
            break;
        }

        case '/': {
            if (next_char(source) == '/') {
                while (*source != '\n') source++;
                continue;
            }
            
            token.type = OPERATOR;
            token.value = (token_value_t){.operator = '/'};
            da_push(tokens, token);
            break;
        }

        default: fprintf(stderr, "Skipping unknown character %c\n", *source);
        }
        source++;
    }

    return tokens;
}
