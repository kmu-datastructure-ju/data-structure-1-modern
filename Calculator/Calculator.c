#include "Calculator.h"
#include "ArrayStack.h"

#include <ctype.h>
#include <limits.h>
#include <stddef.h>
#include <string.h>

static int precedence(char op);
static int isOperator(char token);
static CALCULATOR_STATUS appendPostfixCharacter(
    char* postfix,
    size_t postfixCapacity,
    size_t* index,
    char token
);
static CALCULATOR_STATUS calculateBinary(
    int left,
    int right,
    char op,
    int* outValue
);

CALCULATOR_STATUS infixToPostfix(
    const char* infix,
    char* postfix,
    size_t postfixCapacity
) {
    ArrayStack* operatorStack = NULL;
    CALCULATOR_STATUS status = CALCULATOR_STATUS_SUCCESS;
    size_t infixLength;
    size_t postfixIndex = 0;
    int expectOperand = 1;
    int sawToken = 0;

    if (infix == NULL || postfix == NULL) {
        return CALCULATOR_STATUS_NULL_POINTER;
    }

    if (postfixCapacity == 0) {
        return CALCULATOR_STATUS_OUTPUT_TOO_SMALL;
    }

    postfix[0] = '\0';
    infixLength = strlen(infix);

    if (infixLength == 0) {
        return CALCULATOR_STATUS_EMPTY_EXPRESSION;
    }

    if (infixLength > (size_t)INT_MAX) {
        return CALCULATOR_STATUS_EXPRESSION_TOO_LONG;
    }

    operatorStack = createArrayStack((int)infixLength);
    if (operatorStack == NULL) {
        return CALCULATOR_STATUS_MEMORY_ALLOCATION_FAILED;
    }

    for (size_t i = 0; i < infixLength; i++) {
        unsigned char currentByte = (unsigned char)infix[i];
        char current = infix[i];

        if (isspace(currentByte)) {
            continue;
        }

        sawToken = 1;

        if (current >= '0' && current <= '9') {
            if (!expectOperand) {
                status = CALCULATOR_STATUS_INVALID_EXPRESSION;
                goto cleanup;
            }

            status = appendPostfixCharacter(
                postfix,
                postfixCapacity,
                &postfixIndex,
                current
            );
            if (status != CALCULATOR_STATUS_SUCCESS) {
                goto cleanup;
            }

            expectOperand = 0;
        }
        else if (current == '(') {
            if (!expectOperand) {
                status = CALCULATOR_STATUS_INVALID_EXPRESSION;
                goto cleanup;
            }

            if (pushArrayStack(operatorStack, (stackElement)current)
                != STATUS_SUCCESS) {
                status = CALCULATOR_STATUS_STACK_OPERATION_FAILED;
                goto cleanup;
            }
        }
        else if (current == ')') {
            int foundOpeningParenthesis = 0;

            if (expectOperand) {
                status = CALCULATOR_STATUS_INVALID_EXPRESSION;
                goto cleanup;
            }

            while (!emptyArrayStack(operatorStack)) {
                stackElement previousOperator;

                if (popArrayStack(operatorStack, &previousOperator)
                    != STATUS_SUCCESS) {
                    status = CALCULATOR_STATUS_STACK_OPERATION_FAILED;
                    goto cleanup;
                }

                if ((char)previousOperator == '(') {
                    foundOpeningParenthesis = 1;
                    break;
                }

                status = appendPostfixCharacter(
                    postfix,
                    postfixCapacity,
                    &postfixIndex,
                    (char)previousOperator
                );
                if (status != CALCULATOR_STATUS_SUCCESS) {
                    goto cleanup;
                }
            }

            if (!foundOpeningParenthesis) {
                status = CALCULATOR_STATUS_MISMATCHED_PARENTHESES;
                goto cleanup;
            }

            expectOperand = 0;
        }
        else if (isOperator(current)) {
            if (expectOperand) {
                status = CALCULATOR_STATUS_INVALID_EXPRESSION;
                goto cleanup;
            }

            while (!emptyArrayStack(operatorStack)) {
                stackElement previousOperator;

                if (peekArrayStack(operatorStack, &previousOperator)
                    != STATUS_SUCCESS) {
                    status = CALCULATOR_STATUS_STACK_OPERATION_FAILED;
                    goto cleanup;
                }

                if ((char)previousOperator == '(' ||
                    precedence((char)previousOperator) < precedence(current)) {
                    break;
                }

                if (popArrayStack(operatorStack, &previousOperator)
                    != STATUS_SUCCESS) {
                    status = CALCULATOR_STATUS_STACK_OPERATION_FAILED;
                    goto cleanup;
                }

                status = appendPostfixCharacter(
                    postfix,
                    postfixCapacity,
                    &postfixIndex,
                    (char)previousOperator
                );
                if (status != CALCULATOR_STATUS_SUCCESS) {
                    goto cleanup;
                }
            }

            if (pushArrayStack(operatorStack, (stackElement)current)
                != STATUS_SUCCESS) {
                status = CALCULATOR_STATUS_STACK_OPERATION_FAILED;
                goto cleanup;
            }

            expectOperand = 1;
        }
        else {
            status = CALCULATOR_STATUS_INVALID_CHARACTER;
            goto cleanup;
        }
    }

    if (!sawToken) {
        status = CALCULATOR_STATUS_EMPTY_EXPRESSION;
        goto cleanup;
    }

    if (expectOperand) {
        status = CALCULATOR_STATUS_INVALID_EXPRESSION;
        goto cleanup;
    }

    while (!emptyArrayStack(operatorStack)) {
        stackElement op;

        if (popArrayStack(operatorStack, &op) != STATUS_SUCCESS) {
            status = CALCULATOR_STATUS_STACK_OPERATION_FAILED;
            goto cleanup;
        }

        if ((char)op == '(' || (char)op == ')') {
            status = CALCULATOR_STATUS_MISMATCHED_PARENTHESES;
            goto cleanup;
        }

        status = appendPostfixCharacter(
            postfix,
            postfixCapacity,
            &postfixIndex,
            (char)op
        );
        if (status != CALCULATOR_STATUS_SUCCESS) {
            goto cleanup;
        }
    }

cleanup:
    if (destroyArrayStack(operatorStack) != STATUS_SUCCESS &&
        status == CALCULATOR_STATUS_SUCCESS) {
        status = CALCULATOR_STATUS_STACK_OPERATION_FAILED;
    }

    if (status != CALCULATOR_STATUS_SUCCESS) {
        postfix[0] = '\0';
    }

    return status;
}

CALCULATOR_STATUS evalPostfix(const char* postfix, int* outValue) {
    ArrayStack* valueStack = NULL;
    CALCULATOR_STATUS status = CALCULATOR_STATUS_SUCCESS;
    size_t postfixLength;
    int sawToken = 0;

    if (postfix == NULL || outValue == NULL) {
        return CALCULATOR_STATUS_NULL_POINTER;
    }

    postfixLength = strlen(postfix);
    if (postfixLength == 0) {
        return CALCULATOR_STATUS_EMPTY_EXPRESSION;
    }

    if (postfixLength > (size_t)INT_MAX) {
        return CALCULATOR_STATUS_EXPRESSION_TOO_LONG;
    }

    valueStack = createArrayStack((int)postfixLength);
    if (valueStack == NULL) {
        return CALCULATOR_STATUS_MEMORY_ALLOCATION_FAILED;
    }

    for (size_t i = 0; i < postfixLength; i++) {
        unsigned char currentByte = (unsigned char)postfix[i];
        char current = postfix[i];

        if (isspace(currentByte)) {
            continue;
        }

        sawToken = 1;

        if (current >= '0' && current <= '9') {
            if (pushArrayStack(valueStack, current - '0') != STATUS_SUCCESS) {
                status = CALCULATOR_STATUS_STACK_OPERATION_FAILED;
                goto cleanup;
            }
        }
        else if (isOperator(current)) {
            stackElement right;
            stackElement left;
            int operationValue;

            if (popArrayStack(valueStack, &right) == STATUS_EMPTY) {
                status = CALCULATOR_STATUS_INVALID_EXPRESSION;
                goto cleanup;
            }

            if (popArrayStack(valueStack, &left) != STATUS_SUCCESS) {
                status = CALCULATOR_STATUS_INVALID_EXPRESSION;
                goto cleanup;
            }

            status = calculateBinary(left, right, current, &operationValue);
            if (status != CALCULATOR_STATUS_SUCCESS) {
                goto cleanup;
            }

            if (pushArrayStack(valueStack, operationValue) != STATUS_SUCCESS) {
                status = CALCULATOR_STATUS_STACK_OPERATION_FAILED;
                goto cleanup;
            }
        }
        else {
            status = CALCULATOR_STATUS_INVALID_CHARACTER;
            goto cleanup;
        }
    }

    if (!sawToken) {
        status = CALCULATOR_STATUS_EMPTY_EXPRESSION;
        goto cleanup;
    }

    if (sizeArrayStack(valueStack) != 1) {
        status = CALCULATOR_STATUS_INVALID_EXPRESSION;
        goto cleanup;
    }

    if (popArrayStack(valueStack, outValue) != STATUS_SUCCESS) {
        status = CALCULATOR_STATUS_STACK_OPERATION_FAILED;
    }

cleanup:
    if (destroyArrayStack(valueStack) != STATUS_SUCCESS &&
        status == CALCULATOR_STATUS_SUCCESS) {
        status = CALCULATOR_STATUS_STACK_OPERATION_FAILED;
    }

    return status;
}

const char* calculatorStatusString(CALCULATOR_STATUS status) {
    switch (status) {
    case CALCULATOR_STATUS_SUCCESS:
        return "success";
    case CALCULATOR_STATUS_NULL_POINTER:
        return "null pointer";
    case CALCULATOR_STATUS_EMPTY_EXPRESSION:
        return "empty expression";
    case CALCULATOR_STATUS_INVALID_CHARACTER:
        return "invalid character";
    case CALCULATOR_STATUS_INVALID_EXPRESSION:
        return "invalid expression";
    case CALCULATOR_STATUS_MISMATCHED_PARENTHESES:
        return "mismatched parentheses";
    case CALCULATOR_STATUS_OUTPUT_TOO_SMALL:
        return "postfix output buffer is too small";
    case CALCULATOR_STATUS_EXPRESSION_TOO_LONG:
        return "expression is too long";
    case CALCULATOR_STATUS_MEMORY_ALLOCATION_FAILED:
        return "memory allocation failed";
    case CALCULATOR_STATUS_STACK_OPERATION_FAILED:
        return "array stack operation failed";
    case CALCULATOR_STATUS_DIVISION_BY_ZERO:
        return "division by zero";
    case CALCULATOR_STATUS_ARITHMETIC_OVERFLOW:
        return "integer arithmetic overflow";
    default:
        return "unknown status";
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

static CALCULATOR_STATUS appendPostfixCharacter(
    char* postfix,
    size_t postfixCapacity,
    size_t* index,
    char token
) {
    if (*index + 1 >= postfixCapacity) {
        return CALCULATOR_STATUS_OUTPUT_TOO_SMALL;
    }

    postfix[*index] = token;
    (*index)++;
    postfix[*index] = '\0';

    return CALCULATOR_STATUS_SUCCESS;
}

static CALCULATOR_STATUS calculateBinary(
    int left,
    int right,
    char op,
    int* outValue
) {
    if (outValue == NULL) {
        return CALCULATOR_STATUS_NULL_POINTER;
    }

    switch (op) {
    case '+':
        if ((right > 0 && left > INT_MAX - right) ||
            (right < 0 && left < INT_MIN - right)) {
            return CALCULATOR_STATUS_ARITHMETIC_OVERFLOW;
        }
        *outValue = left + right;
        return CALCULATOR_STATUS_SUCCESS;

    case '-':
        if ((right < 0 && left > INT_MAX + right) ||
            (right > 0 && left < INT_MIN + right)) {
            return CALCULATOR_STATUS_ARITHMETIC_OVERFLOW;
        }
        *outValue = left - right;
        return CALCULATOR_STATUS_SUCCESS;

    case '*':
        if (left > 0) {
            if ((right > 0 && left > INT_MAX / right) ||
                (right < 0 && right < INT_MIN / left)) {
                return CALCULATOR_STATUS_ARITHMETIC_OVERFLOW;
            }
        }
        else if (left < 0) {
            if ((right > 0 && left < INT_MIN / right) ||
                (right < 0 && left < INT_MAX / right)) {
                return CALCULATOR_STATUS_ARITHMETIC_OVERFLOW;
            }
        }
        *outValue = left * right;
        return CALCULATOR_STATUS_SUCCESS;

    case '/':
        if (right == 0) {
            return CALCULATOR_STATUS_DIVISION_BY_ZERO;
        }
        if (left == INT_MIN && right == -1) {
            return CALCULATOR_STATUS_ARITHMETIC_OVERFLOW;
        }
        *outValue = left / right;
        return CALCULATOR_STATUS_SUCCESS;

    default:
        return CALCULATOR_STATUS_INVALID_CHARACTER;
    }
}
