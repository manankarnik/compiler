#ifndef LEXER_H_
#define LEXER_H_

#include "da.h"

typedef enum TokenType {
    NUMBER,
    OPERATOR,
    SEMICOLON
} token_type_t;

typedef union TokenValue {
    int  number;
    char operator;
} token_value_t;

typedef struct Token {
    token_type_t  type;
    token_value_t value;
} token_t;

typedef struct Tokens {
    token_t *items;
    size_t  count;
    size_t  capacity;
} tokens_t;

tokens_t *tokenize(char *source);

#endif // LEXER_H_
