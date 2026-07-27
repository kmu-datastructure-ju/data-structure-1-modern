#ifndef ARRAY_LIST_H
#define ARRAY_LIST_H

typedef int elementArrayList;

typedef enum errorType {
    ERROR_NONE = 0,
    ERROR_NULL_POINTER,
    ERROR_INVALID_CAPACITY,
    ERROR_MEMORY_ALLOCATION,
    ERROR_EMPTY,
    ERROR_FULL,
    ERROR_OUT_OF_RANGE
} ERROR;

typedef struct arrayListType {
    elementArrayList* data;
    int size;
    int capacity;
} arrayList;

typedef struct arrayListResultType {
    ERROR error;
    arrayList* value;
} arrayListResult;

typedef struct arrayListIntResultType {
    ERROR error;
    int value;
} arrayListIntResult;

typedef struct elementArrayListResultType {
    ERROR error;
    elementArrayList value;
} elementArrayListResult;

extern arrayListResult createArrayList(int capacity);
extern ERROR destroyArrayList(arrayList* al);

extern arrayListIntResult isEmptyArrayList(const arrayList* al);
extern arrayListIntResult isFullArrayList(const arrayList* al);
extern arrayListIntResult sizeArrayList(const arrayList* al);
extern arrayListIntResult capacityArrayList(const arrayList* al);

extern ERROR insertArrayList(arrayList* al, int pos,elementArrayList item);
extern elementArrayListResult deleteArrayList(arrayList* al, int pos);
extern ERROR initArrayList(arrayList* al);
extern elementArrayListResult getItemArrayList(const arrayList* al, int pos);
extern ERROR replaceItemArrayList(arrayList* al, int pos, elementArrayList item);
extern ERROR printArrayList(const arrayList* al);

#endif