#ifndef LINKED_DEQUE_H
#define LINKED_DEQUE_H

typedef int elementDeque;

typedef enum linkedDequeStatusType {
    STATUS_SUCCESS = 0,
    STATUS_NULL_POINTER,
    STATUS_MEMORY_ALLOCATION,
    STATUS_EMPTY
} STATUS;

typedef struct linkedDequeNodeType {
    struct linkedDequeNodeType* prev;
    struct linkedDequeNodeType* next;
    elementDeque data;
} LinkedDequeNode;

typedef struct linkedDequeType {
    LinkedDequeNode head;
    int size;
} LinkedDeque;

extern LinkedDeque* createLinkedDeque(void);
extern STATUS destroyLinkedDeque(LinkedDeque* deque);

extern int emptyLinkedDeque(const LinkedDeque* deque);
extern int fullLinkedDeque(const LinkedDeque* deque);
extern int sizeLinkedDeque(const LinkedDeque* deque);

extern STATUS insertFrontLinkedDeque(
    LinkedDeque* deque,
    elementDeque item
);
extern STATUS insertRearLinkedDeque(
    LinkedDeque* deque,
    elementDeque item
);
extern STATUS deleteFrontLinkedDeque(
    LinkedDeque* deque,
    elementDeque* outItem
);
extern STATUS deleteRearLinkedDeque(
    LinkedDeque* deque,
    elementDeque* outItem
);
extern STATUS peekFrontLinkedDeque(
    const LinkedDeque* deque,
    elementDeque* outItem
);
extern STATUS peekRearLinkedDeque(
    const LinkedDeque* deque,
    elementDeque* outItem
);
extern STATUS clearLinkedDeque(LinkedDeque* deque);
extern STATUS printLinkedDeque(const LinkedDeque* deque);

#endif
