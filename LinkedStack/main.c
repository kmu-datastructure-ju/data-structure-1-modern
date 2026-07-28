#include "LinkedStack.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    LinkedStack* stack = createLinkedStack();
    stackElement item;

    if (stack == NULL) {
        fprintf(stderr, "Failed to create linked stack.\n");
        return EXIT_FAILURE;
    }

    if (pushLinkedStack(stack, 10) != STATUS_SUCCESS ||
        pushLinkedStack(stack, 20) != STATUS_SUCCESS ||
        pushLinkedStack(stack, 30) != STATUS_SUCCESS) {
        fprintf(stderr, "Push failed.\n");
        destroyLinkedStack(stack);
        return EXIT_FAILURE;
    }

    printLinkedStack(stack);
    printf("Size: %d\n", sizeLinkedStack(stack));

    if (peekLinkedStack(stack, &item) == STATUS_SUCCESS) {
        printf("Top item: %d\n", item);
    }

    if (popLinkedStack(stack, &item) == STATUS_SUCCESS) {
        printf("Popped item: %d\n", item);
    }

    printLinkedStack(stack);

    clearLinkedStack(stack);
    printf("Is empty: %d\n", emptyLinkedStack(stack));

    if (popLinkedStack(stack, &item) == STATUS_EMPTY) {
        printf("Cannot pop from an empty stack.\n");
    }

    if (destroyLinkedStack(stack) != STATUS_SUCCESS) {
        return EXIT_FAILURE;
    }

    stack = NULL;
    return EXIT_SUCCESS;
}
