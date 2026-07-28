#include "CircularLinkedList.h"

#include <stdio.h>
#include <stdlib.h>

static PointType* createNode(PointType item) {
    PointType* node = malloc(sizeof(*node));

    if (node == NULL) {
        return NULL;
    }

    node->x = item.x;
    node->y = item.y;
    node->next = NULL;

    return node;
}

static PointType* nodeAt(CLinkedList* list, int position) {
    PointType* current = list->tail->next;

    for (int i = 0; i < position; i++) {
        current = current->next;
    }

    return current;
}

static const PointType* constNodeAt(
    const CLinkedList* list,
    int position
) {
    const PointType* current = list->tail->next;

    for (int i = 0; i < position; i++) {
        current = current->next;
    }

    return current;
}

static void copyItem(const PointType* source, PointType* destination) {
    destination->x = source->x;
    destination->y = source->y;
    destination->next = NULL;
}

CLinkedList* createCLinkedList(void) {
    CLinkedList* list = malloc(sizeof(*list));

    if (list == NULL) {
        return NULL;
    }

    list->tail = NULL;
    list->size = 0;

    return list;
}

STATUS destroyCLinkedList(CLinkedList* list) {
    STATUS status;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    status = clearCLinkedList(list);
    if (status != STATUS_SUCCESS) {
        return status;
    }

    free(list);

    return STATUS_SUCCESS;
}

STATUS clearCLinkedList(CLinkedList* list) {
    PointType* current;
    int nodeCount;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (list->size == 0) {
        list->tail = NULL;
        return STATUS_SUCCESS;
    }

    current = list->tail->next;
    nodeCount = list->size;

    for (int i = 0; i < nodeCount; i++) {
        PointType* next = current->next;
        free(current);
        current = next;
    }

    list->tail = NULL;
    list->size = 0;

    return STATUS_SUCCESS;
}

int isEmptyCLinkedList(const CLinkedList* list) {
    if (list == NULL) {
        return -1;
    }

    return list->size == 0;
}

int sizeCLinkedList(const CLinkedList* list) {
    if (list == NULL) {
        return -1;
    }

    return list->size;
}

STATUS insertFirstCLinkedList(CLinkedList* list, PointType item) {
    PointType* node;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    node = createNode(item);
    if (node == NULL) {
        return STATUS_MEMORY_ALLOCATION_FAILED;
    }

    if (list->size == 0) {
        node->next = node;
        list->tail = node;
    }
    else {
        node->next = list->tail->next;
        list->tail->next = node;
    }

    list->size++;

    return STATUS_SUCCESS;
}

STATUS insertLastCLinkedList(CLinkedList* list, PointType item) {
    STATUS status;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    status = insertFirstCLinkedList(list, item);
    if (status != STATUS_SUCCESS) {
        return status;
    }

    list->tail = list->tail->next;

    return STATUS_SUCCESS;
}

STATUS insertAtCLinkedList(
    CLinkedList* list,
    int position,
    PointType item
) {
    PointType* node;
    PointType* previous;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (position < 0 || position > list->size) {
        return STATUS_OUT_OF_RANGE;
    }

    if (position == 0) {
        return insertFirstCLinkedList(list, item);
    }

    if (position == list->size) {
        return insertLastCLinkedList(list, item);
    }

    node = createNode(item);
    if (node == NULL) {
        return STATUS_MEMORY_ALLOCATION_FAILED;
    }

    previous = nodeAt(list, position - 1);
    node->next = previous->next;
    previous->next = node;
    list->size++;

    return STATUS_SUCCESS;
}

STATUS deleteFirstCLinkedList(
    CLinkedList* list,
    PointType* outItem
) {
    PointType* target;

    if (list == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyCLinkedList(list)) {
        return STATUS_EMPTY;
    }

    target = list->tail->next;
    copyItem(target, outItem);

    if (list->size == 1) {
        list->tail = NULL;
    }
    else {
        list->tail->next = target->next;
    }

    free(target);
    list->size--;

    return STATUS_SUCCESS;
}

STATUS deleteLastCLinkedList(
    CLinkedList* list,
    PointType* outItem
) {
    PointType* previous;
    PointType* target;

    if (list == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyCLinkedList(list)) {
        return STATUS_EMPTY;
    }

    if (list->size == 1) {
        return deleteFirstCLinkedList(list, outItem);
    }

    previous = nodeAt(list, list->size - 2);
    target = list->tail;
    copyItem(target, outItem);

    previous->next = target->next;
    list->tail = previous;
    list->size--;

    free(target);

    return STATUS_SUCCESS;
}

STATUS deleteAtCLinkedList(
    CLinkedList* list,
    int position,
    PointType* outItem
) {
    PointType* previous;
    PointType* target;

    if (list == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyCLinkedList(list)) {
        return STATUS_EMPTY;
    }

    if (position < 0 || position >= list->size) {
        return STATUS_OUT_OF_RANGE;
    }

    if (position == 0) {
        return deleteFirstCLinkedList(list, outItem);
    }

    if (position == list->size - 1) {
        return deleteLastCLinkedList(list, outItem);
    }

    previous = nodeAt(list, position - 1);
    target = previous->next;
    previous->next = target->next;
    list->size--;

    copyItem(target, outItem);
    free(target);

    return STATUS_SUCCESS;
}

STATUS getItemCLinkedList(
    const CLinkedList* list,
    int position,
    PointType* outItem
) {
    const PointType* node;

    if (list == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyCLinkedList(list)) {
        return STATUS_EMPTY;
    }

    if (position < 0 || position >= list->size) {
        return STATUS_OUT_OF_RANGE;
    }

    node = constNodeAt(list, position);
    copyItem(node, outItem);

    return STATUS_SUCCESS;
}

STATUS replaceItemCLinkedList(
    CLinkedList* list,
    int position,
    PointType item
) {
    PointType* node;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyCLinkedList(list)) {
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

STATUS printCLinkedList(const CLinkedList* list) {
    const PointType* current;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    printf("Circular LinkedList:\n");
    printf("Size: %d\n", list->size);

    if (list->size == 0) {
        return STATUS_SUCCESS;
    }

    current = list->tail->next;

    for (int i = 0; i < list->size; i++) {
        printf(
            "[%d] x: %d, y: %d, next: %p\n",
            i,
            current->x,
            current->y,
            (void*)current->next
        );
        current = current->next;
    }

    return STATUS_SUCCESS;
}
