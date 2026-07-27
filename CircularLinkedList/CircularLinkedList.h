#ifndef C_LINKED_LIST_H
#define C_LINKED_LIST_H

typedef struct pointType {
    int x;
    int y;
    struct pointType* next;
} PointType;

typedef struct cLinkedListType {
    PointType* tail;
    int size;
} CLinkedList;

typedef enum errorType {
    ERROR_NONE = 0,
    ERROR_NULL_POINTER,
    ERROR_MEMORY_ALLOCATION,
    ERROR_EMPTY,
    ERROR_OUT_OF_RANGE
} ERROR;

typedef struct cLinkedListResultType {
    ERROR error;
    CLinkedList* value;
} cLinkedListResult;

typedef struct cLinkedListIntResultType {
    ERROR error;
    int value;
} cLinkedListIntResult;

typedef struct pointTypeResultType {
    ERROR error;
    PointType value;
} pointTypeResult;

extern cLinkedListResult createCLinkedList(void);
extern ERROR destroyCLinkedList(CLinkedList* list);
extern ERROR initCLinkedList(CLinkedList* list);

extern cLinkedListIntResult isEmptyCLinkedList(const CLinkedList* list);
extern cLinkedListIntResult sizeCLinkedList(const CLinkedList* list);

extern ERROR insertFirstCLinkedList(CLinkedList* list, PointType item);
extern ERROR insertLastCLinkedList(CLinkedList* list, PointType item);
extern ERROR insertAtCLinkedList(
    CLinkedList* list,
    int position,
    PointType item
);

extern pointTypeResult deleteFirstCLinkedList(CLinkedList* list);
extern pointTypeResult deleteLastCLinkedList(CLinkedList* list);
extern pointTypeResult deleteAtCLinkedList(CLinkedList* list, int position);

extern pointTypeResult getItemCLinkedList(
    const CLinkedList* list,
    int position
);
extern ERROR replaceItemCLinkedList(
    CLinkedList* list,
    int position,
    PointType item
);

extern ERROR printCLinkedList(const CLinkedList* list);

#endif