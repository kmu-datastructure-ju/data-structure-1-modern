#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stddef.h>

typedef struct pointType {
    int x;
    int y;
    struct pointType* next;
} PointType;

typedef struct linkedListType {
    PointType* head;
    int size;
} LinkedList;

typedef enum errorType {
    ERROR_NONE = 0,
    ERROR_NULL_POINTER,
    ERROR_MEMORY_ALLOCATION,
    ERROR_EMPTY,
    ERROR_OUT_OF_RANGE,
    ERROR_NODE_NOT_FOUND
} ERROR;

typedef struct linkedListResultType {
    ERROR error;
    LinkedList* value;
} linkedListResult;

typedef struct linkedListIntResultType {
    ERROR error;
    int value;
} linkedListIntResult;

typedef struct pointTypeResultType {
    ERROR error;
    PointType value;
} pointTypeResult;

extern linkedListResult createLinkedList(void);
extern ERROR destroyLinkedList(LinkedList* list);
extern ERROR initLinkedList(LinkedList* list);

extern linkedListIntResult isEmptyLinkedList(const LinkedList* list);
extern linkedListIntResult sizeLinkedList(const LinkedList* list);

extern ERROR insertFirstLinkedList(LinkedList* list, PointType item);
extern ERROR insertLastLinkedList(LinkedList* list, PointType item);
extern ERROR insertAtLinkedList(LinkedList* list, int position, PointType item);
extern ERROR insertItemLinkedList(
    LinkedList* list,
    PointType* previous,
    PointType item
);

extern pointTypeResult deleteFirstLinkedList(LinkedList* list);
extern pointTypeResult deleteLastLinkedList(LinkedList* list);
extern pointTypeResult deleteAtLinkedList(LinkedList* list, int position);

extern pointTypeResult getItemLinkedList(
    const LinkedList* list,
    int position
);
extern ERROR replaceItemLinkedList(
    LinkedList* list,
    int position,
    PointType item
);

extern ERROR printLinkedList(const LinkedList* list);

#endif