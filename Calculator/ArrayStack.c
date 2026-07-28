#include "ArrayStack.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

ArrayStack* createArrayStack(int capacity) {
    ArrayStack* stack;

    if (capacity <= 0) {
        return NULL;
    }

    if ((size_t)capacity > SIZE_MAX / sizeof(stackElement)) {
        return NULL;
    }

    stack = malloc(sizeof(*stack));
    if (stack == NULL) {
        return NULL;
    }

    stack->data = malloc(sizeof(*stack->data) * (size_t)capacity);
    if (stack->data == NULL) {
        free(stack);
        return NULL;
    }

    stack->top = -1;
    stack->capacity = capacity;

    return stack;
}

STATUS destroyArrayStack(ArrayStack* stack) {
    if (stack == NULL) {
        return STATUS_NULL_POINTER;
    }

    free(stack->data);
    stack->data = NULL;
    free(stack);

    return STATUS_SUCCESS;
}

int emptyArrayStack(const ArrayStack* stack) {
    if (stack == NULL) {
        return -1;
    }

    return stack->top == -1;
}

int fullArrayStack(const ArrayStack* stack) {
    if (stack == NULL) {
        return -1;
    }

    return stack->top == stack->capacity - 1;
}

int sizeArrayStack(const ArrayStack* stack) {
    if (stack == NULL) {
        return -1;
    }

    return stack->top + 1;
}

int capacityArrayStack(const ArrayStack* stack) {
    if (stack == NULL) {
        return -1;
    }

    return stack->capacity;
}

STATUS pushArrayStack(ArrayStack* stack, stackElement item) {
    if (stack == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (fullArrayStack(stack)) {
        return STATUS_FULL;
    }

    stack->data[++stack->top] = item;

    return STATUS_SUCCESS;
}

STATUS popArrayStack(ArrayStack* stack, stackElement* outItem) {
    if (stack == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (emptyArrayStack(stack)) {
        return STATUS_EMPTY;
    }

    *outItem = stack->data[stack->top--];

    return STATUS_SUCCESS;
}

STATUS peekArrayStack(const ArrayStack* stack, stackElement* outItem) {
    if (stack == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (emptyArrayStack(stack)) {
        return STATUS_EMPTY;
    }

    *outItem = stack->data[stack->top];

    return STATUS_SUCCESS;
}

STATUS clearArrayStack(ArrayStack* stack) {
    if (stack == NULL) {
        return STATUS_NULL_POINTER;
    }

    stack->top = -1;

    return STATUS_SUCCESS;
}

STATUS printArrayStack(const ArrayStack* stack) {
    if (stack == NULL) {
        return STATUS_NULL_POINTER;
    }

    printf("Array Stack:\n");
    printf(
        "Size: %d, Capacity: %d, Top: %d\n",
        stack->top + 1,
        stack->capacity,
        stack->top
    );
    printf("Data: ");

    for (int i = 0; i <= stack->top; i++) {
        printf("%d", stack->data[i]);

        if (i < stack->top) {
            printf(", ");
        }
    }

    printf("\n");

    return STATUS_SUCCESS;
}
