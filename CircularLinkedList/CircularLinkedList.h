#ifndef CIRCULAR_LINKED_LIST_H
#define CIRCULAR_LINKED_LIST_H

typedef struct pointType {
    int x;
    int y;
    struct pointType* next;
} PointType;

typedef struct cLinkedListType {
    PointType* tail;
    int size;
} CLinkedList;

typedef enum statusType {
    STATUS_SUCCESS = 0,
    STATUS_NULL_POINTER,
    STATUS_MEMORY_ALLOCATION_FAILED,
    STATUS_EMPTY,
    STATUS_OUT_OF_RANGE
} STATUS;

extern CLinkedList* createCLinkedList(void);
extern STATUS destroyCLinkedList(CLinkedList* list);
extern STATUS clearCLinkedList(CLinkedList* list);

extern int isEmptyCLinkedList(const CLinkedList* list);
extern int sizeCLinkedList(const CLinkedList* list);

extern STATUS insertFirstCLinkedList(CLinkedList* list, PointType item);
extern STATUS insertLastCLinkedList(CLinkedList* list, PointType item);
extern STATUS insertAtCLinkedList(
    CLinkedList* list,
    int position,
    PointType item
);

extern STATUS deleteFirstCLinkedList(
    CLinkedList* list,
    PointType* outItem
);
extern STATUS deleteLastCLinkedList(
    CLinkedList* list,
    PointType* outItem
);
extern STATUS deleteAtCLinkedList(
    CLinkedList* list,
    int position,
    PointType* outItem
);

extern STATUS getItemCLinkedList(
    const CLinkedList* list,
    int position,
    PointType* outItem
);
extern STATUS replaceItemCLinkedList(
    CLinkedList* list,
    int position,
    PointType item
);

extern STATUS printCLinkedList(const CLinkedList* list);

#endif
