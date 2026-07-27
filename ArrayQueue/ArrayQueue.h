#ifndef ARRAY_QUEUE_H
#define ARRAY_QUEUE_H

typedef int queueElement;

typedef enum errorType {
    ERROR_NONE = 0,
    ERROR_NULL_POINTER,
    ERROR_INVALID_CAPACITY,
    ERROR_MEMORY_ALLOCATION,
    ERROR_EMPTY,
    ERROR_FULL
} ERROR;

typedef struct arrayQueueType {
    int front;
    int rear;
    int count;
    int capacity;
    queueElement* data;
} ArrayQueue;

typedef struct arrayQueueResultType {
    ERROR error;
    ArrayQueue* value;
} arrayQueueResult;

typedef struct arrayQueueIntResultType {
    ERROR error;
    int value;
} arrayQueueIntResult;

typedef struct queueElementResultType {
    ERROR error;
    queueElement value;
} queueElementResult;

extern arrayQueueResult createArrayQueue(int capacity);
extern ERROR destroyArrayQueue(ArrayQueue* q);

extern arrayQueueIntResult emptyArrayQueue(const ArrayQueue* q);
extern arrayQueueIntResult fullArrayQueue(const ArrayQueue* q);
extern arrayQueueIntResult sizeArrayQueue(const ArrayQueue* q);
extern arrayQueueIntResult capacityArrayQueue(const ArrayQueue* q);

extern ERROR enqueueArrayQueue(ArrayQueue* q, queueElement item);
extern queueElementResult dequeueArrayQueue(ArrayQueue* q);
extern queueElementResult peekArrayQueue(const ArrayQueue* q);
extern ERROR initArrayQueue(ArrayQueue* q);
extern ERROR printArrayQueue(const ArrayQueue* q);

#endif