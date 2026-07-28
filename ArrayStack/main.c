#include "ArrayStack.h"

#include <stdio.h>
#include <stdlib.h>

static const char* statusString(STATUS status) {
    switch (status) {
    case STATUS_SUCCESS:
        return "success";
    case STATUS_NULL_POINTER:
        return "null pointer";
    case STATUS_EMPTY:
        return "stack is empty";
    case STATUS_FULL:
        return "stack is full";
    default:
        return "unknown status";
    }
}

int main(void) {
    ArrayStack* stack = createArrayStack(3);
    stackElement item;
    STATUS status;

    if (stack == NULL) {
        fprintf(stderr, "Failed to create stack.\n");
        return EXIT_FAILURE;
    }

    pushArrayStack(stack, 10);
    pushArrayStack(stack, 20);
    pushArrayStack(stack, 30);
    printArrayStack(stack);

    status = pushArrayStack(stack, 40);
    printf("Fourth push: %s\n", statusString(status));

    status = peekArrayStack(stack, &item);
    if (status == STATUS_SUCCESS) {
        printf("Top item: %d\n", item);
    }

    status = popArrayStack(stack, &item);
    if (status == STATUS_SUCCESS) {
        printf("Popped: %d\n", item);
    }

    printArrayStack(stack);
    printf("Size: %d\n", sizeArrayStack(stack));
    printf("Capacity: %d\n", capacityArrayStack(stack));
    printf("Is empty: %d\n", emptyArrayStack(stack));
    printf("Is full: %d\n", fullArrayStack(stack));

    clearArrayStack(stack);
    printArrayStack(stack);

    status = popArrayStack(stack, &item);
    printf("Pop after clear: %s\n", statusString(status));

    status = destroyArrayStack(stack);
    if (status != STATUS_SUCCESS) {
        fprintf(stderr, "destroy failed: %s\n", statusString(status));
        return EXIT_FAILURE;
    }

    stack = NULL;
    return EXIT_SUCCESS;
}
