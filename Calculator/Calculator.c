#include <ctype.h>
#include <limits.h>
#include <stddef.h>
#include <string.h>

#include "Calculator.h"
#include "ArrayStack.h"

static int precedence(char op);
static int isOperator(char token);
static CALCULATOR_ERROR mapStackCreationError(ERROR error);
static CALCULATOR_ERROR appendPostfixCharacter(
    char* postfix,
    size_t postfixCapacity,
    size_t* index,
    char token
);
static calculatorIntResult calculateBinary(int left, int right, char op);

CALCULATOR_ERROR infixToPostfix(
    const char* infix,
    char* postfix,
    size_t postfixCapacity
) {
    arrayStackResult stackResult;
    ArrayStack* operatorStack = NULL;
    CALCULATOR_ERROR error = CALCULATOR_ERROR_NONE;
    size_t infixLength;
    size_t postfixIndex = 0;
    int expectOperand = 1;
    int sawToken = 0;

    if (infix == NULL || postfix == NULL) {
        return CALCULATOR_ERROR_NULL_POINTER;
    }

    if (postfixCapacity == 0) {
        return CALCULATOR_ERROR_OUTPUT_TOO_SMALL;
    }

    postfix[0] = '\0';
    infixLength = strlen(infix);

    if (infixLength == 0) {
        return CALCULATOR_ERROR_EMPTY_EXPRESSION;
    }

    if (infixLength > (size_t)INT_MAX) {
        return CALCULATOR_ERROR_EXPRESSION_TOO_LONG;
    }

    stackResult = createArrayStack((int)infixLength);
    if (stackResult.error != ERROR_NONE) {
        return mapStackCreationError(stackResult.error);
    }

    operatorStack = stackResult.value;

    for (size_t i = 0; i < infixLength; i++) {
        unsigned char currentByte = (unsigned char)infix[i];
        char current = infix[i];

        if (isspace(currentByte)) {
            continue;
        }

        sawToken = 1;

        if (current >= '0' && current <= '9') {
            if (!expectOperand) {
                error = CALCULATOR_ERROR_INVALID_EXPRESSION;
                goto cleanup;
            }

            error = appendPostfixCharacter(
                postfix,
                postfixCapacity,
                &postfixIndex,
                current
            );
            if (error != CALCULATOR_ERROR_NONE) {
                goto cleanup;
            }

            expectOperand = 0;
        }
        else if (current == '(') {
            if (!expectOperand) {
                error = CALCULATOR_ERROR_INVALID_EXPRESSION;
                goto cleanup;
            }

            if (pushArrayStack(operatorStack, (stackElement)current)
                != ERROR_NONE) {
                error = CALCULATOR_ERROR_STACK;
                goto cleanup;
            }
        }
        else if (current == ')') {
            int foundOpeningParenthesis = 0;

            if (expectOperand) {
                error = CALCULATOR_ERROR_INVALID_EXPRESSION;
                goto cleanup;
            }

            while (1) {
                stackElementResult popResult = popArrayStack(operatorStack);

                if (popResult.error == ERROR_EMPTY) {
                    break;
                }
                if (popResult.error != ERROR_NONE) {
                    error = CALCULATOR_ERROR_STACK;
                    goto cleanup;
                }

                if ((char)popResult.value == '(') {
                    foundOpeningParenthesis = 1;
                    break;
                }

                error = appendPostfixCharacter(
                    postfix,
                    postfixCapacity,
                    &postfixIndex,
                    (char)popResult.value
                );
                if (error != CALCULATOR_ERROR_NONE) {
                    goto cleanup;
                }
            }

            if (!foundOpeningParenthesis) {
                error = CALCULATOR_ERROR_MISMATCHED_PARENTHESES;
                goto cleanup;
            }

            expectOperand = 0;
        }
        else if (isOperator(current)) {
            if (expectOperand) {
                error = CALCULATOR_ERROR_INVALID_EXPRESSION;
                goto cleanup;
            }

            while (1) {
                stackElementResult peekResult = peekArrayStack(operatorStack);

                if (peekResult.error == ERROR_EMPTY) {
                    break;
                }
                if (peekResult.error != ERROR_NONE) {
                    error = CALCULATOR_ERROR_STACK;
                    goto cleanup;
                }

                if ((char)peekResult.value == '(' ||
                    precedence((char)peekResult.value) < precedence(current)) {
                    break;
                }

                {
                    stackElementResult popResult = popArrayStack(operatorStack);

                    if (popResult.error != ERROR_NONE) {
                        error = CALCULATOR_ERROR_STACK;
                        goto cleanup;
                    }

                    error = appendPostfixCharacter(
                        postfix,
                        postfixCapacity,
                        &postfixIndex,
                        (char)popResult.value
                    );
                    if (error != CALCULATOR_ERROR_NONE) {
                        goto cleanup;
                    }
                }
            }

            if (pushArrayStack(operatorStack, (stackElement)current)
                != ERROR_NONE) {
                error = CALCULATOR_ERROR_STACK;
                goto cleanup;
            }

            expectOperand = 1;
        }
        else {
            error = CALCULATOR_ERROR_INVALID_CHARACTER;
            goto cleanup;
        }
    }

    if (!sawToken) {
        error = CALCULATOR_ERROR_EMPTY_EXPRESSION;
        goto cleanup;
    }

    if (expectOperand) {
        error = CALCULATOR_ERROR_INVALID_EXPRESSION;
        goto cleanup;
    }

    while (1) {
        stackElementResult popResult = popArrayStack(operatorStack);
        char op;

        if (popResult.error == ERROR_EMPTY) {
            break;
        }
        if (popResult.error != ERROR_NONE) {
            error = CALCULATOR_ERROR_STACK;
            goto cleanup;
        }

        op = (char)popResult.value;
        if (op == '(' || op == ')') {
            error = CALCULATOR_ERROR_MISMATCHED_PARENTHESES;
            goto cleanup;
        }

        error = appendPostfixCharacter(
            postfix,
            postfixCapacity,
            &postfixIndex,
            op
        );
        if (error != CALCULATOR_ERROR_NONE) {
            goto cleanup;
        }
    }

    postfix[postfixIndex] = '\0';

cleanup:
    if (operatorStack != NULL) {
        ERROR destroyError = destroyArrayStack(operatorStack);

        if (error == CALCULATOR_ERROR_NONE && destroyError != ERROR_NONE) {
            error = CALCULATOR_ERROR_STACK;
        }
    }

    if (error != CALCULATOR_ERROR_NONE) {
        postfix[0] = '\0';
    }

    return error;
}

calculatorIntResult evalPostfix(const char* postfix) {
    calculatorIntResult result = { CALCULATOR_ERROR_NONE, 0 };
    arrayStackResult stackResult;
    ArrayStack* valueStack = NULL;
    size_t postfixLength;
    int sawToken = 0;

    if (postfix == NULL) {
        result.error = CALCULATOR_ERROR_NULL_POINTER;
        return result;
    }

    postfixLength = strlen(postfix);
    if (postfixLength == 0) {
        result.error = CALCULATOR_ERROR_EMPTY_EXPRESSION;
        return result;
    }

    if (postfixLength > (size_t)INT_MAX) {
        result.error = CALCULATOR_ERROR_EXPRESSION_TOO_LONG;
        return result;
    }

    stackResult = createArrayStack((int)postfixLength);
    if (stackResult.error != ERROR_NONE) {
        result.error = mapStackCreationError(stackResult.error);
        return result;
    }

    valueStack = stackResult.value;

    for (size_t i = 0; i < postfixLength; i++) {
        unsigned char currentByte = (unsigned char)postfix[i];
        char current = postfix[i];

        if (isspace(currentByte)) {
            continue;
        }

        sawToken = 1;

        if (current >= '0' && current <= '9') {
            if (pushArrayStack(valueStack, current - '0') != ERROR_NONE) {
                result.error = CALCULATOR_ERROR_STACK;
                goto cleanup;
            }
        }
        else if (isOperator(current)) {
            stackElementResult rightResult = popArrayStack(valueStack);
            stackElementResult leftResult;
            calculatorIntResult operationResult;

            if (rightResult.error == ERROR_EMPTY) {
                result.error = CALCULATOR_ERROR_INVALID_EXPRESSION;
                goto cleanup;
            }
            if (rightResult.error != ERROR_NONE) {
                result.error = CALCULATOR_ERROR_STACK;
                goto cleanup;
            }

            leftResult = popArrayStack(valueStack);
            if (leftResult.error == ERROR_EMPTY) {
                result.error = CALCULATOR_ERROR_INVALID_EXPRESSION;
                goto cleanup;
            }
            if (leftResult.error != ERROR_NONE) {
                result.error = CALCULATOR_ERROR_STACK;
                goto cleanup;
            }

            operationResult = calculateBinary(
                leftResult.value,
                rightResult.value,
                current
            );
            if (operationResult.error != CALCULATOR_ERROR_NONE) {
                result.error = operationResult.error;
                goto cleanup;
            }

            if (pushArrayStack(valueStack, operationResult.value)
                != ERROR_NONE) {
                result.error = CALCULATOR_ERROR_STACK;
                goto cleanup;
            }
        }
        else {
            result.error = CALCULATOR_ERROR_INVALID_CHARACTER;
            goto cleanup;
        }
    }

    if (!sawToken) {
        result.error = CALCULATOR_ERROR_EMPTY_EXPRESSION;
        goto cleanup;
    }

    {
        arrayStackIntResult sizeResult = sizeArrayStack(valueStack);

        if (sizeResult.error != ERROR_NONE) {
            result.error = CALCULATOR_ERROR_STACK;
            goto cleanup;
        }

        if (sizeResult.value != 1) {
            result.error = CALCULATOR_ERROR_INVALID_EXPRESSION;
            goto cleanup;
        }
    }

    {
        stackElementResult finalResult = popArrayStack(valueStack);

        if (finalResult.error != ERROR_NONE) {
            result.error = CALCULATOR_ERROR_STACK;
            goto cleanup;
        }

        result.value = finalResult.value;
    }

cleanup:
    if (valueStack != NULL) {
        ERROR destroyError = destroyArrayStack(valueStack);

        if (result.error == CALCULATOR_ERROR_NONE &&
            destroyError != ERROR_NONE) {
            result.error = CALCULATOR_ERROR_STACK;
        }
    }

    return result;
}

const char* calculatorErrorString(CALCULATOR_ERROR error) {
    switch (error) {
    case CALCULATOR_ERROR_NONE:
        return "no error";
    case CALCULATOR_ERROR_NULL_POINTER:
        return "null pointer";
    case CALCULATOR_ERROR_EMPTY_EXPRESSION:
        return "empty expression";
    case CALCULATOR_ERROR_INVALID_CHARACTER:
        return "invalid character";
    case CALCULATOR_ERROR_INVALID_EXPRESSION:
        return "invalid expression";
    case CALCULATOR_ERROR_MISMATCHED_PARENTHESES:
        return "mismatched parentheses";
    case CALCULATOR_ERROR_OUTPUT_TOO_SMALL:
        return "postfix output buffer is too small";
    case CALCULATOR_ERROR_EXPRESSION_TOO_LONG:
        return "expression is too long";
    case CALCULATOR_ERROR_MEMORY_ALLOCATION:
        return "memory allocation failed";
    case CALCULATOR_ERROR_STACK:
        return "array stack operation failed";
    case CALCULATOR_ERROR_DIVISION_BY_ZERO:
        return "division by zero";
    case CALCULATOR_ERROR_ARITHMETIC_OVERFLOW:
        return "integer arithmetic overflow";
    default:
        return "unknown calculator error";
    }
}

static int precedence(char op) {
    switch (op) {
    case '*':
    case '/':
        return 2;
    case '+':
    case '-':
        return 1;
    default:
        return 0;
    }
}

static int isOperator(char token) {
    return token == '+' || token == '-' || token == '*' || token == '/';
}

static CALCULATOR_ERROR mapStackCreationError(ERROR error) {
    if (error == ERROR_MEMORY_ALLOCATION) {
        return CALCULATOR_ERROR_MEMORY_ALLOCATION;
    }

    return CALCULATOR_ERROR_STACK;
}

static CALCULATOR_ERROR appendPostfixCharacter(
    char* postfix,
    size_t postfixCapacity,
    size_t* index,
    char token
) {
    if (*index + 1 >= postfixCapacity) {
        return CALCULATOR_ERROR_OUTPUT_TOO_SMALL;
    }

    postfix[*index] = token;
    (*index)++;
    postfix[*index] = '\0';

    return CALCULATOR_ERROR_NONE;
}

static calculatorIntResult calculateBinary(int left, int right, char op) {
    calculatorIntResult result = { CALCULATOR_ERROR_NONE, 0 };

    switch (op) {
    case '+':
        if ((right > 0 && left > INT_MAX - right) ||
            (right < 0 && left < INT_MIN - right)) {
            result.error = CALCULATOR_ERROR_ARITHMETIC_OVERFLOW;
            return result;
        }
        result.value = left + right;
        return result;

    case '-':
        if ((right < 0 && left > INT_MAX + right) ||
            (right > 0 && left < INT_MIN + right)) {
            result.error = CALCULATOR_ERROR_ARITHMETIC_OVERFLOW;
            return result;
        }
        result.value = left - right;
        return result;

    case '*':
        if (left > 0) {
            if ((right > 0 && left > INT_MAX / right) ||
                (right < 0 && right < INT_MIN / left)) {
                result.error = CALCULATOR_ERROR_ARITHMETIC_OVERFLOW;
                return result;
            }
        }
        else if (left < 0) {
            if ((right > 0 && left < INT_MIN / right) ||
                (right < 0 && left < INT_MAX / right)) {
                result.error = CALCULATOR_ERROR_ARITHMETIC_OVERFLOW;
                return result;
            }
        }
        result.value = left * right;
        return result;

    case '/':
        if (right == 0) {
            result.error = CALCULATOR_ERROR_DIVISION_BY_ZERO;
            return result;
        }
        if (left == INT_MIN && right == -1) {
            result.error = CALCULATOR_ERROR_ARITHMETIC_OVERFLOW;
            return result;
        }
        result.value = left / right;
        return result;

    default:
        result.error = CALCULATOR_ERROR_INVALID_CHARACTER;
        return result;
    }
}