#ifndef D_LINKED_LIST_H
#define D_LINKED_LIST_H

typedef struct pointType {
    int x;
    int y;
    struct pointType* prev;
    struct pointType* next;
} PointType;

typedef struct dLinkedListType {
    PointType head;
    int size;
} DLinkedList;

typedef enum errorType {
    ERROR_NONE = 0,
    ERROR_NULL_POINTER,
    ERROR_MEMORY_ALLOCATION,
    ERROR_EMPTY,
    ERROR_OUT_OF_RANGE
} ERROR;

typedef struct dLinkedListResultType {
    ERROR error;
    DLinkedList* value;
} dLinkedListResult;

typedef struct dLinkedListIntResultType {
    ERROR error;
    int value;
} dLinkedListIntResult;

typedef struct pointTypeResultType {
    ERROR error;
    PointType value;
} pointTypeResult;

extern dLinkedListResult createDLinkedList(void);
extern ERROR destroyDLinkedList(DLinkedList* list);
extern ERROR initDLinkedList(DLinkedList* list);

extern dLinkedListIntResult isEmptyDLinkedList(const DLinkedList* list);
extern dLinkedListIntResult sizeDLinkedList(const DLinkedList* list);

extern ERROR insertFirstDLinkedList(DLinkedList* list, PointType item);
extern ERROR insertLastDLinkedList(DLinkedList* list, PointType item);
extern ERROR insertAtDLinkedList(
    DLinkedList* list,
    int position,
    PointType item
);

extern pointTypeResult deleteFirstDLinkedList(DLinkedList* list);
extern pointTypeResult deleteLastDLinkedList(DLinkedList* list);
extern pointTypeResult deleteAtDLinkedList(DLinkedList* list, int position);

extern pointTypeResult getItemDLinkedList(
    const DLinkedList* list,
    int position
);
extern ERROR replaceItemDLinkedList(
    DLinkedList* list,
    int position,
    PointType item
);

extern ERROR printDLinkedList(const DLinkedList* list);
extern ERROR printReverseDLinkedList(const DLinkedList* list);

#endif