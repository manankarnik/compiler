#ifndef INTERPRETER_H_
#define INTERPRETER_H_

#include "parser.h"

typedef enum ResultType {
    OK,
    ERROR,
} result_type_t;

typedef struct Result {
    result_type_t type;
    char *message;
    int value;
} result_t;

result_t *interpret(node_t *expr);

#endif // INTERPRETER_H_
