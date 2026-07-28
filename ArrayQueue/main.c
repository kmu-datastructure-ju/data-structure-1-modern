#include "ArrayQueue.h"

#include <stdio.h>
#include <stdlib.h>

static const char* statusString(STATUS status) {
    switch (status) {
    case STATUS_SUCCESS:
        return "success";
    case STATUS_NULL_POINTER:
        return "null pointer";
    case STATUS_EMPTY:
        return "queue is empty";
    case STATUS_FULL:
        return "queue is full";
    default:
        return "unknown status";
    }
}

int main(void) {
    ArrayQueue* queue = createArrayQueue(3);
    queueElement item;
    STATUS status;

    if (queue == NULL) {
        fprintf(stderr, "Failed to create queue.\n");
        return EXIT_FAILURE;
    }

    status = enqueueArrayQueue(queue, 10);
    if (status != STATUS_SUCCESS) {
        fprintf(stderr, "enqueue failed: %s\n", statusString(status));
    }

    enqueueArrayQueue(queue, 20);
    enqueueArrayQueue(queue, 30);
    printArrayQueue(queue);

    status = enqueueArrayQueue(queue, 40);
    printf("Fourth enqueue: %s\n", statusString(status));

    status = peekArrayQueue(queue, &item);
    if (status == STATUS_SUCCESS) {
        printf("Front item: %d\n", item);
    }

    dequeueArrayQueue(queue, &item);
    printf("Dequeued: %d\n", item);

    enqueueArrayQueue(queue, 40);
    printArrayQueue(queue);

    printf("Size: %d\n", sizeArrayQueue(queue));
    printf("Capacity: %d\n", capacityArrayQueue(queue));
    printf("Is empty: %d\n", emptyArrayQueue(queue));
    printf("Is full: %d\n", fullArrayQueue(queue));

    clearArrayQueue(queue);
    printArrayQueue(queue);

    status = dequeueArrayQueue(queue, &item);
    printf("Dequeue after clear: %s\n", statusString(status));

    status = destroyArrayQueue(queue);
    if (status != STATUS_SUCCESS) {
        fprintf(stderr, "destroy failed: %s\n", statusString(status));
        return EXIT_FAILURE;
    }

    queue = NULL;
    return EXIT_SUCCESS;
}
