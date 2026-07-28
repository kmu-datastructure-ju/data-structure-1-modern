#include "LinkedStack.h"

#include <stdio.h>
#include <stdlib.h>

static LinkedStackNode* createNode(stackElement item) {
    LinkedStackNode* node = malloc(sizeof(*node));

    if (node == NULL) {
        return NULL;
    }

    node->data = item;
    node->next = NULL;

    return node;
}

LinkedStack* createLinkedStack(void) {
    LinkedStack* stack = malloc(sizeof(*stack));

    if (stack == NULL) {
        return NULL;
    }

    stack->top = NULL;
    stack->size = 0;

    return stack;
}

STATUS destroyLinkedStack(LinkedStack* stack) {
    STATUS status;

    if (stack == NULL) {
        return STATUS_NULL_POINTER;
    }

    status = clearLinkedStack(stack);
    if (status != STATUS_SUCCESS) {
        return status;
    }

    free(stack);
    return STATUS_SUCCESS;
}

int emptyLinkedStack(const LinkedStack* stack) {
    if (stack == NULL) {
        return -1;
    }

    return stack->size == 0;
}

int fullLinkedStack(const LinkedStack* stack) {
    if (stack == NULL) {
        return -1;
    }

    return 0;
}

int sizeLinkedStack(const LinkedStack* stack) {
    if (stack == NULL) {
        return -1;
    }

    return stack->size;
}

STATUS pushLinkedStack(
    LinkedStack* stack,
    stackElement item
) {
    LinkedStackNode* node;

    if (stack == NULL) {
        return STATUS_NULL_POINTER;
    }

    node = createNode(item);
    if (node == NULL) {
        return STATUS_MEMORY_ALLOCATION;
    }

    node->next = stack->top;
    stack->top = node;
    stack->size++;

    return STATUS_SUCCESS;
}

STATUS popLinkedStack(
    LinkedStack* stack,
    stackElement* outItem
) {
    LinkedStackNode* target;

    if (stack == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (stack->top == NULL) {
        return STATUS_EMPTY;
    }

    target = stack->top;
    *outItem = target->data;
    stack->top = target->next;

    free(target);
    stack->size--;

    return STATUS_SUCCESS;
}

STATUS peekLinkedStack(
    const LinkedStack* stack,
    stackElement* outItem
) {
    if (stack == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (stack->top == NULL) {
        return STATUS_EMPTY;
    }

    *outItem = stack->top->data;
    return STATUS_SUCCESS;
}

STATUS clearLinkedStack(LinkedStack* stack) {
    LinkedStackNode* current;

    if (stack == NULL) {
        return STATUS_NULL_POINTER;
    }

    current = stack->top;

    while (current != NULL) {
        LinkedStackNode* next = current->next;
        free(current);
        current = next;
    }

    stack->top = NULL;
    stack->size = 0;

    return STATUS_SUCCESS;
}

STATUS printLinkedStack(const LinkedStack* stack) {
    const LinkedStackNode* current;
    int index;

    if (stack == NULL) {
        return STATUS_NULL_POINTER;
    }

    printf("Linked Stack:\n");
    printf("Size: %d\n", stack->size);

    current = stack->top;
    index = stack->size - 1;

    while (current != NULL) {
        printf("[%d] %d", index, current->data);

        if (current == stack->top) {
            printf(" <- top");
        }

        printf("\n");
        current = current->next;
        index--;
    }

    return STATUS_SUCCESS;
}
