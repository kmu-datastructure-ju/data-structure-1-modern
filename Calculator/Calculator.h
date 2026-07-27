#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <stddef.h>

typedef enum calculatorErrorType {
    CALCULATOR_ERROR_NONE = 0,
    CALCULATOR_ERROR_NULL_POINTER,
    CALCULATOR_ERROR_EMPTY_EXPRESSION,
    CALCULATOR_ERROR_INVALID_CHARACTER,
    CALCULATOR_ERROR_INVALID_EXPRESSION,
    CALCULATOR_ERROR_MISMATCHED_PARENTHESES,
    CALCULATOR_ERROR_OUTPUT_TOO_SMALL,
    CALCULATOR_ERROR_EXPRESSION_TOO_LONG,
    CALCULATOR_ERROR_MEMORY_ALLOCATION,
    CALCULATOR_ERROR_STACK,
    CALCULATOR_ERROR_DIVISION_BY_ZERO,
    CALCULATOR_ERROR_ARITHMETIC_OVERFLOW
} CALCULATOR_ERROR;

typedef struct calculatorIntResultType {
    CALCULATOR_ERROR error;
    int value;
} calculatorIntResult;

extern CALCULATOR_ERROR infixToPostfix(
    const char* infix,
    char* postfix,
    size_t postfixCapacity
);

extern calculatorIntResult evalPostfix(const char* postfix);

extern const char* calculatorErrorString(CALCULATOR_ERROR error);

#endif