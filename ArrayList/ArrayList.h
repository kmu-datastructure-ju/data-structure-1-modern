#ifndef ARRAY_LIST_H
#define ARRAY_LIST_H

typedef int elementArrayList;

typedef enum statusType {
    STATUS_SUCCESS = 0,
    STATUS_NULL_POINTER,
    STATUS_INVALID_CAPACITY,
    STATUS_MEMORY_ALLOCATION,
    STATUS_EMPTY,
    STATUS_FULL,
    STATUS_OUT_OF_RANGE
} STATUS;

typedef struct arrayListType {
    elementArrayList* data;
    int size;
    int capacity;
} arrayList;

extern arrayList* createArrayList(int capacity);
extern STATUS destroyArrayList(arrayList* al);

/* These query functions return -1 when al is NULL. */
extern int isEmptyArrayList(const arrayList* al);
extern int isFullArrayList(const arrayList* al);
extern int sizeArrayList(const arrayList* al);
extern int capacityArrayList(const arrayList* al);

extern STATUS insertArrayList(
    arrayList* al,
    int pos,
    elementArrayList item
);

extern STATUS deleteArrayList(
    arrayList* al,
    int pos,
    elementArrayList* outItem
);

extern STATUS clearArrayList(arrayList* al);

extern STATUS getItemArrayList(
    const arrayList* al,
    int pos,
    elementArrayList* outItem
);

extern STATUS replaceItemArrayList(
    arrayList* al,
    int pos,
    elementArrayList item
);

extern STATUS printArrayList(const arrayList* al);

#endif