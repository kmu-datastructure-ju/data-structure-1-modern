#include "ArrayQueue.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

ArrayQueue* createArrayQueue(int capacity) {
    ArrayQueue* queue;

    if (capacity <= 0) {
        return NULL;
    }

    if ((size_t)capacity > SIZE_MAX / sizeof(queueElement)) {
        return NULL;
    }

    queue = malloc(sizeof(*queue));
    if (queue == NULL) {
        return NULL;
    }

    queue->data = malloc(sizeof(*queue->data) * (size_t)capacity);
    if (queue->data == NULL) {
        free(queue);
        return NULL;
    }

    queue->front = 0;
    queue->rear = 0;
    queue->count = 0;
    queue->capacity = capacity;

    return queue;
}

STATUS destroyArrayQueue(ArrayQueue* queue) {
    if (queue == NULL) {
        return STATUS_NULL_POINTER;
    }

    free(queue->data);
    queue->data = NULL;
    free(queue);

    return STATUS_SUCCESS;
}

int emptyArrayQueue(const ArrayQueue* queue) {
    if (queue == NULL) {
        return -1;
    }

    return queue->count == 0;
}

int fullArrayQueue(const ArrayQueue* queue) {
    if (queue == NULL) {
        return -1;
    }

    return queue->count == queue->capacity;
}

int sizeArrayQueue(const ArrayQueue* queue) {
    if (queue == NULL) {
        return -1;
    }

    return queue->count;
}

int capacityArrayQueue(const ArrayQueue* queue) {
    if (queue == NULL) {
        return -1;
    }

    return queue->capacity;
}

STATUS enqueueArrayQueue(ArrayQueue* queue, queueElement item) {
    if (queue == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (fullArrayQueue(queue)) {
        return STATUS_FULL;
    }

    queue->data[queue->rear] = item;
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->count++;

    return STATUS_SUCCESS;
}

STATUS dequeueArrayQueue(ArrayQueue* queue, queueElement* outItem) {
    if (queue == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (emptyArrayQueue(queue)) {
        return STATUS_EMPTY;
    }

    *outItem = queue->data[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->count--;

    return STATUS_SUCCESS;
}

STATUS peekArrayQueue(const ArrayQueue* queue, queueElement* outItem) {
    if (queue == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (emptyArrayQueue(queue)) {
        return STATUS_EMPTY;
    }

    *outItem = queue->data[queue->front];

    return STATUS_SUCCESS;
}

STATUS clearArrayQueue(ArrayQueue* queue) {
    if (queue == NULL) {
        return STATUS_NULL_POINTER;
    }

    queue->front = 0;
    queue->rear = 0;
    queue->count = 0;

    return STATUS_SUCCESS;
}

STATUS printArrayQueue(const ArrayQueue* queue) {
    int index;

    if (queue == NULL) {
        return STATUS_NULL_POINTER;
    }

    printf("Array Queue:\n");
    printf("Size: %d, Capacity: %d\n", queue->count, queue->capacity);
    printf("Front: %d, Rear: %d\n", queue->front, queue->rear);
    printf("Data: ");

    index = queue->front;
    for (int i = 0; i < queue->count; i++) {
        printf("%d", queue->data[index]);

        if (i < queue->count - 1) {
            printf(", ");
        }

        index = (index + 1) % queue->capacity;
    }

    printf("\n");

    return STATUS_SUCCESS;
}
