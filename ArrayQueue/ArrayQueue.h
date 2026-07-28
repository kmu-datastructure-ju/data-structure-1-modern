#ifndef ARRAY_QUEUE_H
#define ARRAY_QUEUE_H

typedef int queueElement;

typedef enum statusType {
    STATUS_SUCCESS = 0,
    STATUS_NULL_POINTER,
    STATUS_EMPTY,
    STATUS_FULL
} STATUS;

typedef struct arrayQueueType {
    int front;
    int rear;
    int count;
    int capacity;
    queueElement* data;
} ArrayQueue;

extern ArrayQueue* createArrayQueue(int capacity);
extern STATUS destroyArrayQueue(ArrayQueue* queue);

extern int emptyArrayQueue(const ArrayQueue* queue);
extern int fullArrayQueue(const ArrayQueue* queue);
extern int sizeArrayQueue(const ArrayQueue* queue);
extern int capacityArrayQueue(const ArrayQueue* queue);

extern STATUS enqueueArrayQueue(ArrayQueue* queue, queueElement item);
extern STATUS dequeueArrayQueue(ArrayQueue* queue, queueElement* outItem);
extern STATUS peekArrayQueue(const ArrayQueue* queue, queueElement* outItem);
extern STATUS clearArrayQueue(ArrayQueue* queue);
extern STATUS printArrayQueue(const ArrayQueue* queue);

#endif
