#ifndef LINKED_QUEUE_H
#define LINKED_QUEUE_H

#include "Status.h"

typedef struct jobType {
    int processID;
    int arrivalTime;
    int cpuTime;
    int remainTime;
} Job;

typedef Job queueElement;

typedef struct linkedQueueNodeType {
    queueElement data;
    struct linkedQueueNodeType* next;
} LinkedQueueNode;

typedef struct linkedQueueType {
    LinkedQueueNode* front;
    LinkedQueueNode* rear;
    int size;
} LinkedQueue;

extern LinkedQueue* createLinkedQueue(void);
extern STATUS destroyLinkedQueue(LinkedQueue* queue);

extern int emptyLinkedQueue(const LinkedQueue* queue);
extern int fullLinkedQueue(const LinkedQueue* queue);
extern int sizeLinkedQueue(const LinkedQueue* queue);

extern STATUS enqueueLinkedQueue(
    LinkedQueue* queue,
    queueElement item
);
extern STATUS dequeueLinkedQueue(
    LinkedQueue* queue,
    queueElement* outItem
);
extern STATUS peekLinkedQueue(
    const LinkedQueue* queue,
    queueElement* outItem
);
extern STATUS clearLinkedQueue(LinkedQueue* queue);
extern STATUS printLinkedQueue(const LinkedQueue* queue);

#endif
