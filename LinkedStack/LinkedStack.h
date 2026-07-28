#ifndef LINKED_STACK_H
#define LINKED_STACK_H

typedef int stackElement;

typedef enum linkedStackStatusType {
    STATUS_SUCCESS = 0,
    STATUS_NULL_POINTER,
    STATUS_MEMORY_ALLOCATION,
    STATUS_EMPTY
} STATUS;

typedef struct linkedStackNodeType {
    stackElement data;
    struct linkedStackNodeType* next;
} LinkedStackNode;

typedef struct linkedStackType {
    LinkedStackNode* top;
    int size;
} LinkedStack;

extern LinkedStack* createLinkedStack(void);
extern STATUS destroyLinkedStack(LinkedStack* stack);

extern int emptyLinkedStack(const LinkedStack* stack);
extern int fullLinkedStack(const LinkedStack* stack);
extern int sizeLinkedStack(const LinkedStack* stack);

extern STATUS pushLinkedStack(
    LinkedStack* stack,
    stackElement item
);
extern STATUS popLinkedStack(
    LinkedStack* stack,
    stackElement* outItem
);
extern STATUS peekLinkedStack(
    const LinkedStack* stack,
    stackElement* outItem
);
extern STATUS clearLinkedStack(LinkedStack* stack);
extern STATUS printLinkedStack(const LinkedStack* stack);

#endif
