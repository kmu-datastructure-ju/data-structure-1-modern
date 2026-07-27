#include <stdio.h>
#include <stdlib.h>

#include "ArrayStack.h"

static const char* errorToString(ERROR error) {
    switch (error) {
    case ERROR_NONE:
        return "ERROR_NONE";
    case ERROR_NULL_POINTER:
        return "ERROR_NULL_POINTER";
    case ERROR_INVALID_CAPACITY:
        return "ERROR_INVALID_CAPACITY";
    case ERROR_MEMORY_ALLOCATION:
        return "ERROR_MEMORY_ALLOCATION";
    case ERROR_EMPTY:
        return "ERROR_EMPTY";
    case ERROR_FULL:
        return "ERROR_FULL";
    default:
        return "ERROR_UNKNOWN";
    }
}

static int checkError(ERROR error, const char* operation) {
    if (error == ERROR_NONE) {
        return 1;
    }

    fprintf(stderr, "%s failed: %s\n", operation, errorToString(error));
    return 0;
}

int main(void) {
    arrayStackResult createResult = createArrayStack(3);
    ArrayStack* stack;
    arrayStackIntResult intResult;
    stackElementResult elementResult;
    ERROR error;

    if (createResult.error != ERROR_NONE) {
        fprintf(stderr, "createArrayStack failed: %s\n",
            errorToString(createResult.error));
        return EXIT_FAILURE;
    }

    stack = createResult.value;

    intResult = emptyArrayStack(stack);
    if (intResult.error != ERROR_NONE) {
        fprintf(stderr, "emptyArrayStack failed: %s\n",
            errorToString(intResult.error));
        destroyArrayStack(stack);
        return EXIT_FAILURE;
    }
    printf("Initially empty: %s\n", intResult.value ? "yes" : "no");

    if (!checkError(pushArrayStack(stack, 10), "pushArrayStack(10)") ||
        !checkError(pushArrayStack(stack, 20), "pushArrayStack(20)") ||
        !checkError(pushArrayStack(stack, 30), "pushArrayStack(30)")) {
        destroyArrayStack(stack);
        return EXIT_FAILURE;
    }

    if (!checkError(printArrayStack(stack), "printArrayStack")) {
        destroyArrayStack(stack);
        return EXIT_FAILURE;
    }

    error = pushArrayStack(stack, 40);
    printf("Push into full stack: %s\n", errorToString(error));

    elementResult = peekArrayStack(stack);
    if (elementResult.error != ERROR_NONE) {
        fprintf(stderr, "peekArrayStack failed: %s\n",
            errorToString(elementResult.error));
        destroyArrayStack(stack);
        return EXIT_FAILURE;
    }
    printf("Top item: %d\n", elementResult.value);

    elementResult = popArrayStack(stack);
    if (elementResult.error != ERROR_NONE) {
        fprintf(stderr, "popArrayStack failed: %s\n",
            errorToString(elementResult.error));
        destroyArrayStack(stack);
        return EXIT_FAILURE;
    }
    printf("Popped item: %d\n", elementResult.value);

    if (!checkError(pushArrayStack(stack, 40), "pushArrayStack(40)")) {
        destroyArrayStack(stack);
        return EXIT_FAILURE;
    }

    intResult = sizeArrayStack(stack);
    if (intResult.error != ERROR_NONE) {
        fprintf(stderr, "sizeArrayStack failed: %s\n",
            errorToString(intResult.error));
        destroyArrayStack(stack);
        return EXIT_FAILURE;
    }
    printf("Current size: %d\n", intResult.value);

    intResult = capacityArrayStack(stack);
    if (intResult.error != ERROR_NONE) {
        fprintf(stderr, "capacityArrayStack failed: %s\n",
            errorToString(intResult.error));
        destroyArrayStack(stack);
        return EXIT_FAILURE;
    }
    printf("Capacity: %d\n", intResult.value);

    if (!checkError(printArrayStack(stack), "printArrayStack")) {
        destroyArrayStack(stack);
        return EXIT_FAILURE;
    }

    if (!checkError(initArrayStack(stack), "initArrayStack")) {
        destroyArrayStack(stack);
        return EXIT_FAILURE;
    }

    elementResult = popArrayStack(stack);
    printf("Pop from empty stack: %s\n", errorToString(elementResult.error));

    if (!checkError(destroyArrayStack(stack), "destroyArrayStack")) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}