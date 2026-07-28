#include "LinkedQueue.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    LinkedQueue* queue = createLinkedQueue();
    queueElement item;

    if (queue == NULL) {
        fprintf(stderr, "Failed to create linked queue.\n");
        return EXIT_FAILURE;
    }

    if (enqueueLinkedQueue(queue, 10) != STATUS_SUCCESS ||
        enqueueLinkedQueue(queue, 20) != STATUS_SUCCESS ||
        enqueueLinkedQueue(queue, 30) != STATUS_SUCCESS) {
        fprintf(stderr, "Enqueue failed.\n");
        destroyLinkedQueue(queue);
        return EXIT_FAILURE;
    }

    printLinkedQueue(queue);
    printf("Size: %d\n", sizeLinkedQueue(queue));

    if (peekLinkedQueue(queue, &item) == STATUS_SUCCESS) {
        printf("Front item: %d\n", item);
    }

    if (dequeueLinkedQueue(queue, &item) == STATUS_SUCCESS) {
        printf("Dequeued item: %d\n", item);
    }

    printLinkedQueue(queue);

    if (clearLinkedQueue(queue) != STATUS_SUCCESS) {
        fprintf(stderr, "Clear failed.\n");
    }

    printf("Is empty: %d\n", emptyLinkedQueue(queue));

    if (dequeueLinkedQueue(queue, &item) == STATUS_EMPTY) {
        printf("Cannot dequeue from an empty queue.\n");
    }

    if (destroyLinkedQueue(queue) != STATUS_SUCCESS) {
        return EXIT_FAILURE;
    }

    queue = NULL;
    return EXIT_SUCCESS;
}
