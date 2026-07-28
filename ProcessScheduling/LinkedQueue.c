#include "LinkedQueue.h"

#include <stdio.h>
#include <stdlib.h>

static LinkedQueueNode* createNode(queueElement item) {
    LinkedQueueNode* node = malloc(sizeof(*node));

    if (node == NULL) {
        return NULL;
    }

    node->data = item;
    node->next = NULL;
    return node;
}

LinkedQueue* createLinkedQueue(void) {
    LinkedQueue* queue = malloc(sizeof(*queue));

    if (queue == NULL) {
        return NULL;
    }

    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    return queue;
}

STATUS destroyLinkedQueue(LinkedQueue* queue) {
    STATUS status;

    if (queue == NULL) {
        return STATUS_NULL_POINTER;
    }

    status = clearLinkedQueue(queue);
    if (status != STATUS_SUCCESS) {
        return status;
    }

    free(queue);
    return STATUS_SUCCESS;
}

int emptyLinkedQueue(const LinkedQueue* queue) {
    return queue == NULL ? -1 : queue->size == 0;
}

int fullLinkedQueue(const LinkedQueue* queue) {
    return queue == NULL ? -1 : 0;
}

int sizeLinkedQueue(const LinkedQueue* queue) {
    return queue == NULL ? -1 : queue->size;
}

STATUS enqueueLinkedQueue(
    LinkedQueue* queue,
    queueElement item
) {
    LinkedQueueNode* node;

    if (queue == NULL) {
        return STATUS_NULL_POINTER;
    }

    node = createNode(item);
    if (node == NULL) {
        return STATUS_MEMORY_ALLOCATION;
    }

    if (queue->rear == NULL) {
        queue->front = node;
        queue->rear = node;
    }
    else {
        queue->rear->next = node;
        queue->rear = node;
    }

    queue->size++;
    return STATUS_SUCCESS;
}

STATUS dequeueLinkedQueue(
    LinkedQueue* queue,
    queueElement* outItem
) {
    LinkedQueueNode* target;

    if (queue == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (queue->size == 0) {
        return STATUS_EMPTY;
    }

    target = queue->front;
    *outItem = target->data;
    queue->front = target->next;
    queue->size--;

    if (queue->size == 0) {
        queue->rear = NULL;
    }

    free(target);
    return STATUS_SUCCESS;
}

STATUS peekLinkedQueue(
    const LinkedQueue* queue,
    queueElement* outItem
) {
    if (queue == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (queue->size == 0) {
        return STATUS_EMPTY;
    }

    *outItem = queue->front->data;
    return STATUS_SUCCESS;
}

STATUS clearLinkedQueue(LinkedQueue* queue) {
    LinkedQueueNode* current;

    if (queue == NULL) {
        return STATUS_NULL_POINTER;
    }

    current = queue->front;
    while (current != NULL) {
        LinkedQueueNode* next = current->next;
        free(current);
        current = next;
    }

    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    return STATUS_SUCCESS;
}

STATUS printLinkedQueue(const LinkedQueue* queue) {
    const LinkedQueueNode* current;

    if (queue == NULL) {
        return STATUS_NULL_POINTER;
    }

    printf("Job Queue (%d): ", queue->size);
    current = queue->front;

    while (current != NULL) {
        printf(
            "[P%d, arrival=%d, cpu=%d, remain=%d]",
            current->data.processID,
            current->data.arrivalTime,
            current->data.cpuTime,
            current->data.remainTime
        );

        if (current->next != NULL) {
            printf(" -> ");
        }
        current = current->next;
    }

    printf("\n");
    return STATUS_SUCCESS;
}
