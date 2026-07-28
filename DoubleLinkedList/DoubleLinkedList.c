#include "DoubleLinkedList.h"

#include <stdio.h>
#include <stdlib.h>

static PointType* createNode(PointType item) {
    PointType* node = malloc(sizeof(*node));

    if (node == NULL) {
        return NULL;
    }

    node->x = item.x;
    node->y = item.y;
    node->prev = NULL;
    node->next = NULL;

    return node;
}

static PointType* nodeAt(DLinkedList* list, int position) {
    if (position < list->size / 2) {
        PointType* current = list->head.next;

        for (int i = 0; i < position; i++) {
            current = current->next;
        }

        return current;
    }

    {
        PointType* current = list->head.prev;

        for (int i = list->size - 1; i > position; i--) {
            current = current->prev;
        }

        return current;
    }
}

static const PointType* constNodeAt(
    const DLinkedList* list,
    int position
) {
    if (position < list->size / 2) {
        const PointType* current = list->head.next;

        for (int i = 0; i < position; i++) {
            current = current->next;
        }

        return current;
    }

    {
        const PointType* current = list->head.prev;

        for (int i = list->size - 1; i > position; i--) {
            current = current->prev;
        }

        return current;
    }
}

static void linkBetween(
    PointType* previous,
    PointType* next,
    PointType* node
) {
    node->prev = previous;
    node->next = next;
    previous->next = node;
    next->prev = node;
}

static void copyItem(const PointType* source, PointType* destination) {
    destination->x = source->x;
    destination->y = source->y;
    destination->prev = NULL;
    destination->next = NULL;
}

static void removeNode(
    DLinkedList* list,
    PointType* target,
    PointType* outItem
) {
    target->prev->next = target->next;
    target->next->prev = target->prev;

    copyItem(target, outItem);
    free(target);
    list->size--;
}

DLinkedList* createDLinkedList(void) {
    DLinkedList* list = malloc(sizeof(*list));

    if (list == NULL) {
        return NULL;
    }

    list->head.x = 0;
    list->head.y = 0;
    list->head.prev = &list->head;
    list->head.next = &list->head;
    list->size = 0;

    return list;
}

STATUS destroyDLinkedList(DLinkedList* list) {
    STATUS status;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    status = clearDLinkedList(list);
    if (status != STATUS_SUCCESS) {
        return status;
    }

    free(list);

    return STATUS_SUCCESS;
}

STATUS clearDLinkedList(DLinkedList* list) {
    PointType* current;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    current = list->head.next;

    while (current != &list->head) {
        PointType* next = current->next;
        free(current);
        current = next;
    }

    list->head.prev = &list->head;
    list->head.next = &list->head;
    list->size = 0;

    return STATUS_SUCCESS;
}

int isEmptyDLinkedList(const DLinkedList* list) {
    if (list == NULL) {
        return -1;
    }

    return list->size == 0;
}

int sizeDLinkedList(const DLinkedList* list) {
    if (list == NULL) {
        return -1;
    }

    return list->size;
}

STATUS insertFirstDLinkedList(DLinkedList* list, PointType item) {
    PointType* node;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    node = createNode(item);
    if (node == NULL) {
        return STATUS_MEMORY_ALLOCATION_FAILED;
    }

    linkBetween(&list->head, list->head.next, node);
    list->size++;

    return STATUS_SUCCESS;
}

STATUS insertLastDLinkedList(DLinkedList* list, PointType item) {
    PointType* node;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    node = createNode(item);
    if (node == NULL) {
        return STATUS_MEMORY_ALLOCATION_FAILED;
    }

    linkBetween(list->head.prev, &list->head, node);
    list->size++;

    return STATUS_SUCCESS;
}

STATUS insertAtDLinkedList(
    DLinkedList* list,
    int position,
    PointType item
) {
    PointType* next;
    PointType* node;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (position < 0 || position > list->size) {
        return STATUS_OUT_OF_RANGE;
    }

    if (position == 0) {
        return insertFirstDLinkedList(list, item);
    }

    if (position == list->size) {
        return insertLastDLinkedList(list, item);
    }

    next = nodeAt(list, position);
    node = createNode(item);
    if (node == NULL) {
        return STATUS_MEMORY_ALLOCATION_FAILED;
    }

    linkBetween(next->prev, next, node);
    list->size++;

    return STATUS_SUCCESS;
}

STATUS deleteFirstDLinkedList(
    DLinkedList* list,
    PointType* outItem
) {
    if (list == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyDLinkedList(list)) {
        return STATUS_EMPTY;
    }

    removeNode(list, list->head.next, outItem);

    return STATUS_SUCCESS;
}

STATUS deleteLastDLinkedList(
    DLinkedList* list,
    PointType* outItem
) {
    if (list == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyDLinkedList(list)) {
        return STATUS_EMPTY;
    }

    removeNode(list, list->head.prev, outItem);

    return STATUS_SUCCESS;
}

STATUS deleteAtDLinkedList(
    DLinkedList* list,
    int position,
    PointType* outItem
) {
    if (list == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyDLinkedList(list)) {
        return STATUS_EMPTY;
    }

    if (position < 0 || position >= list->size) {
        return STATUS_OUT_OF_RANGE;
    }

    removeNode(list, nodeAt(list, position), outItem);

    return STATUS_SUCCESS;
}

STATUS getItemDLinkedList(
    const DLinkedList* list,
    int position,
    PointType* outItem
) {
    const PointType* node;

    if (list == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyDLinkedList(list)) {
        return STATUS_EMPTY;
    }

    if (position < 0 || position >= list->size) {
        return STATUS_OUT_OF_RANGE;
    }

    node = constNodeAt(list, position);
    copyItem(node, outItem);

    return STATUS_SUCCESS;
}

STATUS replaceItemDLinkedList(
    DLinkedList* list,
    int position,
    PointType item
) {
    PointType* node;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyDLinkedList(list)) {
        return STATUS_EMPTY;
    }

    if (position < 0 || position >= list->size) {
        return STATUS_OUT_OF_RANGE;
    }

    node = nodeAt(list, position);
    node->x = item.x;
    node->y = item.y;

    return STATUS_SUCCESS;
}

STATUS printDLinkedList(const DLinkedList* list) {
    const PointType* current;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    printf("Double LinkedList (forward):\n");
    printf("Size: %d\n", list->size);

    current = list->head.next;
    for (int i = 0; i < list->size; i++) {
        printf(
            "[%d] x: %d, y: %d, prev: %p, next: %p\n",
            i,
            current->x,
            current->y,
            (void*)current->prev,
            (void*)current->next
        );
        current = current->next;
    }

    return STATUS_SUCCESS;
}

STATUS printReverseDLinkedList(const DLinkedList* list) {
    const PointType* current;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    printf("Double LinkedList (reverse):\n");
    printf("Size: %d\n", list->size);

    current = list->head.prev;
    for (int i = list->size - 1; i >= 0; i--) {
        printf(
            "[%d] x: %d, y: %d, prev: %p, next: %p\n",
            i,
            current->x,
            current->y,
            (void*)current->prev,
            (void*)current->next
        );
        current = current->prev;
    }

    return STATUS_SUCCESS;
}
