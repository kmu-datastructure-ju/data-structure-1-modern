#include <stdio.h>
#include <stdlib.h>

#include "ArrayQueue.h"

arrayQueueResult createArrayQueue(int capacity) {
    arrayQueueResult result = { ERROR_NONE, NULL };
    ArrayQueue* q;

    if (capacity <= 0) {
        result.error = ERROR_INVALID_CAPACITY;
        return result;
    }

    q = malloc(sizeof(*q));
    if (q == NULL) {
        result.error = ERROR_MEMORY_ALLOCATION;
        return result;
    }

    q->data = malloc(sizeof(*q->data) * (size_t)capacity);
    if (q->data == NULL) {
        free(q);
        result.error = ERROR_MEMORY_ALLOCATION;
        return result;
    }

    q->front = 0;
    q->rear = 0;
    q->count = 0;
    q->capacity = capacity;

    result.value = q;
    return result;
}

ERROR destroyArrayQueue(ArrayQueue* q) {
    if (q == NULL) {
        return ERROR_NULL_POINTER;
    }

    free(q->data);
    free(q);

    return ERROR_NONE;
}

arrayQueueIntResult emptyArrayQueue(const ArrayQueue* q) {
    arrayQueueIntResult result = { ERROR_NONE, 0 };

    if (q == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    result.value = (q->count == 0);
    return result;
}

arrayQueueIntResult fullArrayQueue(const ArrayQueue* q) {
    arrayQueueIntResult result = { ERROR_NONE, 0 };

    if (q == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    result.value = (q->count == q->capacity);
    return result;
}

arrayQueueIntResult sizeArrayQueue(const ArrayQueue* q) {
    arrayQueueIntResult result = { ERROR_NONE, 0 };

    if (q == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    result.value = q->count;
    return result;
}

arrayQueueIntResult capacityArrayQueue(const ArrayQueue* q) {
    arrayQueueIntResult result = { ERROR_NONE, 0 };

    if (q == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    result.value = q->capacity;
    return result;
}

ERROR enqueueArrayQueue(ArrayQueue* q, queueElement item) {
    if (q == NULL) {
        return ERROR_NULL_POINTER;
    }

    if (q->count == q->capacity) {
        return ERROR_FULL;
    }

    q->data[q->rear] = item;
    q->rear = (q->rear + 1) % q->capacity;
    q->count++;

    return ERROR_NONE;
}

queueElementResult dequeueArrayQueue(ArrayQueue* q) {
    queueElementResult result = { ERROR_NONE, 0 };

    if (q == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    if (q->count == 0) {
        result.error = ERROR_EMPTY;
        return result;
    }

    result.value = q->data[q->front];
    q->front = (q->front + 1) % q->capacity;
    q->count--;

    return result;
}

queueElementResult peekArrayQueue(const ArrayQueue* q) {
    queueElementResult result = { ERROR_NONE, 0 };

    if (q == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    if (q->count == 0) {
        result.error = ERROR_EMPTY;
        return result;
    }

    result.value = q->data[q->front];
    return result;
}

ERROR initArrayQueue(ArrayQueue* q) {
    if (q == NULL) {
        return ERROR_NULL_POINTER;
    }

    q->front = 0;
    q->rear = 0;
    q->count = 0;

    return ERROR_NONE;
}

ERROR printArrayQueue(const ArrayQueue* q) {
    int index;

    if (q == NULL) {
        return ERROR_NULL_POINTER;
    }

    printf("Array Queue:\n");
    printf("Size: %d, Capacity: %d\n", q->count, q->capacity);
    printf("Front: %d, Rear: %d\n", q->front, q->rear);
    printf("Data: ");

    index = q->front;
    for (int i = 0; i < q->count; i++) {
        printf("%d", q->data[index]);

        if (i < q->count - 1) {
            printf(", ");
        }

        index = (index + 1) % q->capacity;
    }

    printf("\n");
    return ERROR_NONE;
}