#include <stdio.h>
#include <stdlib.h>

#include "ArrayQueue.h"

static void printError(const char* operation, ERROR error) {
    const char* message;

    switch (error) {
    case ERROR_NONE:
        message = "no error";
        break;
    case ERROR_NULL_POINTER:
        message = "null pointer";
        break;
    case ERROR_INVALID_CAPACITY:
        message = "invalid capacity";
        break;
    case ERROR_MEMORY_ALLOCATION:
        message = "memory allocation failed";
        break;
    case ERROR_EMPTY:
        message = "queue is empty";
        break;
    case ERROR_FULL:
        message = "queue is full";
        break;
    default:
        message = "unknown error";
        break;
    }

    fprintf(stderr, "%s failed: %s\n", operation, message);
}

int main(void) {
    arrayQueueResult createResult;
    arrayQueueIntResult intResult;
    queueElementResult elementResult;
    ArrayQueue* q;
    ERROR error;

    createResult = createArrayQueue(3);
    if (createResult.error != ERROR_NONE) {
        printError("createArrayQueue", createResult.error);
        return EXIT_FAILURE;
    }

    q = createResult.value;

    error = enqueueArrayQueue(q, 10);
    if (error != ERROR_NONE) {
        printError("enqueueArrayQueue", error);
    }

    error = enqueueArrayQueue(q, 20);
    if (error != ERROR_NONE) {
        printError("enqueueArrayQueue", error);
    }

    error = enqueueArrayQueue(q, 30);
    if (error != ERROR_NONE) {
        printError("enqueueArrayQueue", error);
    }

    error = printArrayQueue(q);
    if (error != ERROR_NONE) {
        printError("printArrayQueue", error);
    }

    intResult = fullArrayQueue(q);
    if (intResult.error == ERROR_NONE) {
        printf("Is full: %s\n", intResult.value ? "yes" : "no");
    }
    else {
        printError("fullArrayQueue", intResult.error);
    }

    error = enqueueArrayQueue(q, 40);
    if (error != ERROR_NONE) {
        printError("enqueueArrayQueue(40)", error);
    }

    elementResult = peekArrayQueue(q);
    if (elementResult.error == ERROR_NONE) {
        printf("Front item: %d\n", elementResult.value);
    }
    else {
        printError("peekArrayQueue", elementResult.error);
    }

    elementResult = dequeueArrayQueue(q);
    if (elementResult.error == ERROR_NONE) {
        printf("Dequeued item: %d\n", elementResult.value);
    }
    else {
        printError("dequeueArrayQueue", elementResult.error);
    }

    error = enqueueArrayQueue(q, 40);
    if (error != ERROR_NONE) {
        printError("enqueueArrayQueue(40)", error);
    }

    printf("After wrap-around enqueue:\n");
    error = printArrayQueue(q);
    if (error != ERROR_NONE) {
        printError("printArrayQueue", error);
    }

    intResult = sizeArrayQueue(q);
    if (intResult.error == ERROR_NONE) {
        printf("Current size: %d\n", intResult.value);
    }
    else {
        printError("sizeArrayQueue", intResult.error);
    }

    intResult = capacityArrayQueue(q);
    if (intResult.error == ERROR_NONE) {
        printf("Capacity: %d\n", intResult.value);
    }
    else {
        printError("capacityArrayQueue", intResult.error);
    }

    error = initArrayQueue(q);
    if (error != ERROR_NONE) {
        printError("initArrayQueue", error);
    }

    intResult = emptyArrayQueue(q);
    if (intResult.error == ERROR_NONE) {
        printf("Is empty after initialization: %s\n",
            intResult.value ? "yes" : "no");
    }
    else {
        printError("emptyArrayQueue", intResult.error);
    }

    elementResult = dequeueArrayQueue(q);
    if (elementResult.error != ERROR_NONE) {
        printError("dequeueArrayQueue on empty queue", elementResult.error);
    }

    error = destroyArrayQueue(q);
    if (error != ERROR_NONE) {
        printError("destroyArrayQueue", error);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}