#ifndef DOUBLE_LINKED_LIST_H
#define DOUBLE_LINKED_LIST_H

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

typedef enum statusType {
    STATUS_SUCCESS = 0,
    STATUS_NULL_POINTER,
    STATUS_MEMORY_ALLOCATION_FAILED,
    STATUS_EMPTY,
    STATUS_OUT_OF_RANGE
} STATUS;

extern DLinkedList* createDLinkedList(void);
extern STATUS destroyDLinkedList(DLinkedList* list);
extern STATUS clearDLinkedList(DLinkedList* list);

extern int isEmptyDLinkedList(const DLinkedList* list);
extern int sizeDLinkedList(const DLinkedList* list);

extern STATUS insertFirstDLinkedList(DLinkedList* list, PointType item);
extern STATUS insertLastDLinkedList(DLinkedList* list, PointType item);
extern STATUS insertAtDLinkedList(
    DLinkedList* list,
    int position,
    PointType item
);

extern STATUS deleteFirstDLinkedList(
    DLinkedList* list,
    PointType* outItem
);
extern STATUS deleteLastDLinkedList(
    DLinkedList* list,
    PointType* outItem
);
extern STATUS deleteAtDLinkedList(
    DLinkedList* list,
    int position,
    PointType* outItem
);

extern STATUS getItemDLinkedList(
    const DLinkedList* list,
    int position,
    PointType* outItem
);
extern STATUS replaceItemDLinkedList(
    DLinkedList* list,
    int position,
    PointType item
);

extern STATUS printDLinkedList(const DLinkedList* list);
extern STATUS printReverseDLinkedList(const DLinkedList* list);

#endif
