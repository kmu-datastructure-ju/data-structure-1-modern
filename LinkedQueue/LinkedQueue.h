#ifndef LINKED_QUEUE_H
#define LINKED_QUEUE_H

typedef int queueElement;

typedef enum linkedQueueStatusType {
    STATUS_SUCCESS = 0,
    STATUS_NULL_POINTER,
    STATUS_MEMORY_ALLOCATION,
    STATUS_EMPTY
} STATUS;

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
