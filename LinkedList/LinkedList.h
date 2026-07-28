#ifndef LINKED_LIST_H
#define LINKED_LIST_H

typedef struct pointType {
    int x;
    int y;
    struct pointType* next;
} PointType;

typedef struct linkedListType {
    PointType* head;
    int size;
} LinkedList;

typedef enum statusType {
    STATUS_SUCCESS = 0,
    STATUS_NULL_POINTER,
    STATUS_MEMORY_ALLOCATION_FAILED,
    STATUS_EMPTY,
    STATUS_OUT_OF_RANGE,
    STATUS_NODE_NOT_FOUND
} STATUS;

extern LinkedList* createLinkedList(void);
extern STATUS destroyLinkedList(LinkedList* list);
extern STATUS clearLinkedList(LinkedList* list);

extern int isEmptyLinkedList(const LinkedList* list);
extern int sizeLinkedList(const LinkedList* list);

extern STATUS insertFirstLinkedList(LinkedList* list, PointType item);
extern STATUS insertLastLinkedList(LinkedList* list, PointType item);
extern STATUS insertAtLinkedList(
    LinkedList* list,
    int position,
    PointType item
);
extern STATUS insertItemLinkedList(
    LinkedList* list,
    PointType* previous,
    PointType item
);

extern STATUS deleteFirstLinkedList(
    LinkedList* list,
    PointType* outItem
);
extern STATUS deleteLastLinkedList(
    LinkedList* list,
    PointType* outItem
);
extern STATUS deleteAtLinkedList(
    LinkedList* list,
    int position,
    PointType* outItem
);

extern STATUS getItemLinkedList(
    const LinkedList* list,
    int position,
    PointType* outItem
);
extern STATUS replaceItemLinkedList(
    LinkedList* list,
    int position,
    PointType item
);

extern STATUS printLinkedList(const LinkedList* list);

#endif
