#include <assert.h>
#include <string.h>

#include "arena.h"
#include "interpreter.h"

result_t *interpret(node_t *expr)
{
    result_t *result = arena_alloc(sizeof(result_t));
    result->type = OK;
    if (expr->type == OPERATOR) {
        result_t *lhs = interpret(expr->first_child);
        if (lhs->type == ERROR) return lhs;
        result_t *rhs = interpret(expr->first_child->next);
        if (rhs->type == ERROR) return rhs;
        
        switch (expr->value.operator) {
        case '+': result->value = lhs->value + rhs->value; break;
        case '-': result->value = lhs->value - rhs->value; break;
        case '*': result->value = lhs->value * rhs->value; break;

        case '/': {
            if (rhs->value == 0) result->message = "Division by zero";
            if (lhs == NULL || rhs == NULL || rhs->value == 0) {
                result->type = ERROR;
                return result;
            }
            result->value = lhs->value/rhs->value;
            break;
        }

        default: assert(0 && "Unreachable");
        }
        return result;
    }

    if (expr->type == NUMBER) {
        result->value = expr->value.number;
        return result;
    }

    result->type = ERROR;
    return result;
}
