#include <assert.h>
#include <ctype.h>
#include <string.h>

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
            while (next_char(source) >= '0' &&
                   next_char(source) <= '9') token_end++;
            char number[token_end + 1];
            memcpy(&number, source, token_end * sizeof(char));
            number[token_end] = '\0';
            token.type = NUMBER;
            token.value = (token_value_t){.number = atoi(number)};
            da_push(tokens, token);
            source++;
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
            token.type = OPERATOR;
             token.value = (token_value_t){.operator = '/'};
            da_push(tokens, token);
           break;
        }
        case '0': case '1':
        default: assert(0 && "Unreachable");
        }
        source++;
    }

    return tokens;
}
