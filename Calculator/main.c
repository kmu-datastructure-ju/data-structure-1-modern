#include "Calculator.h"

#include <stdio.h>
#include <stdlib.h>

#define EXPRESSION_CAPACITY 256

int main(void) {
    char infix[EXPRESSION_CAPACITY];
    char postfix[EXPRESSION_CAPACITY];
    int value;
    CALCULATOR_STATUS status;

    printf("Enter an infix expression using single-digit operands: ");

    if (fgets(infix, sizeof(infix), stdin) == NULL) {
        fprintf(stderr, "Failed to read expression.\n");
        return EXIT_FAILURE;
    }

    status = infixToPostfix(infix, postfix, sizeof(postfix));
    if (status != CALCULATOR_STATUS_SUCCESS) {
        fprintf(
            stderr,
            "Conversion failed: %s\n",
            calculatorStatusString(status)
        );
        return EXIT_FAILURE;
    }

    printf("Postfix: %s\n", postfix);

    status = evalPostfix(postfix, &value);
    if (status != CALCULATOR_STATUS_SUCCESS) {
        fprintf(
            stderr,
            "Evaluation failed: %s\n",
            calculatorStatusString(status)
        );
        return EXIT_FAILURE;
    }

    printf("Result: %d\n", value);

    return EXIT_SUCCESS;
}
