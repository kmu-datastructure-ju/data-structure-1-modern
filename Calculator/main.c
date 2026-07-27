#include <stdio.h>
#include <string.h>

#include "calculator.h"

#define EXPRESSION_BUFFER_SIZE 256

int main(void) {
    char infix[EXPRESSION_BUFFER_SIZE];
    char postfix[EXPRESSION_BUFFER_SIZE];
    CALCULATOR_ERROR convertError;
    calculatorIntResult evaluationResult;

    printf("Enter an infix expression using single-digit operands: ");

    if (fgets(infix, sizeof(infix), stdin) == NULL) {
        fprintf(stderr, "Input error.\n");
        return 1;
    }

    infix[strcspn(infix, "\n")] = '\0';

    convertError = infixToPostfix(infix, postfix, sizeof(postfix));
    if (convertError != CALCULATOR_ERROR_NONE) {
        fprintf(
            stderr,
            "Conversion failed: %s\n",
            calculatorErrorString(convertError)
        );
        return 1;
    }

    printf("Postfix: %s\n", postfix);

    evaluationResult = evalPostfix(postfix);
    if (evaluationResult.error != CALCULATOR_ERROR_NONE) {
        fprintf(
            stderr,
            "Evaluation failed: %s\n",
            calculatorErrorString(evaluationResult.error)
        );
        return 1;
    }

    printf("Result: %d\n", evaluationResult.value);
    return 0;
}