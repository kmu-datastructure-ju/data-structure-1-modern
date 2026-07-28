#include "LinkedList.h"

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

static PointType* nodeAt(LinkedList* list, int position) {
    PointType* current = list->head;

    for (int i = 0; i < position; i++) {
        current = current->next;
    }

    return current;
}

static const PointType* constNodeAt(
    const LinkedList* list,
    int position
) {
    const PointType* current = list->head;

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

LinkedList* createLinkedList(void) {
    LinkedList* list = malloc(sizeof(*list));

    if (list == NULL) {
        return NULL;
    }

    list->head = NULL;
    list->size = 0;

    return list;
}

STATUS destroyLinkedList(LinkedList* list) {
    STATUS status;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    status = clearLinkedList(list);
    if (status != STATUS_SUCCESS) {
        return status;
    }

    free(list);

    return STATUS_SUCCESS;
}

STATUS clearLinkedList(LinkedList* list) {
    PointType* current;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    current = list->head;

    while (current != NULL) {
        PointType* next = current->next;
        free(current);
        current = next;
    }

    list->head = NULL;
    list->size = 0;

    return STATUS_SUCCESS;
}

int isEmptyLinkedList(const LinkedList* list) {
    if (list == NULL) {
        return -1;
    }

    return list->size == 0;
}

int sizeLinkedList(const LinkedList* list) {
    if (list == NULL) {
        return -1;
    }

    return list->size;
}

STATUS insertFirstLinkedList(LinkedList* list, PointType item) {
    PointType* node;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    node = createNode(item);
    if (node == NULL) {
        return STATUS_MEMORY_ALLOCATION_FAILED;
    }

    node->next = list->head;
    list->head = node;
    list->size++;

    return STATUS_SUCCESS;
}

STATUS insertLastLinkedList(LinkedList* list, PointType item) {
    PointType* node;
    PointType* last;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyLinkedList(list)) {
        return insertFirstLinkedList(list, item);
    }

    node = createNode(item);
    if (node == NULL) {
        return STATUS_MEMORY_ALLOCATION_FAILED;
    }

    last = nodeAt(list, list->size - 1);
    last->next = node;
    list->size++;

    return STATUS_SUCCESS;
}

STATUS insertAtLinkedList(
    LinkedList* list,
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
        return insertFirstLinkedList(list, item);
    }

    if (position == list->size) {
        return insertLastLinkedList(list, item);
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

STATUS insertItemLinkedList(
    LinkedList* list,
    PointType* previous,
    PointType item
) {
    PointType* current;
    PointType* node;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (previous == NULL) {
        return insertFirstLinkedList(list, item);
    }

    current = list->head;
    while (current != NULL && current != previous) {
        current = current->next;
    }

    if (current == NULL) {
        return STATUS_NODE_NOT_FOUND;
    }

    node = createNode(item);
    if (node == NULL) {
        return STATUS_MEMORY_ALLOCATION_FAILED;
    }

    node->next = previous->next;
    previous->next = node;
    list->size++;

    return STATUS_SUCCESS;
}

STATUS deleteFirstLinkedList(
    LinkedList* list,
    PointType* outItem
) {
    PointType* target;

    if (list == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyLinkedList(list)) {
        return STATUS_EMPTY;
    }

    target = list->head;
    list->head = target->next;
    list->size--;

    copyItem(target, outItem);
    free(target);

    return STATUS_SUCCESS;
}

STATUS deleteLastLinkedList(
    LinkedList* list,
    PointType* outItem
) {
    PointType* previous;
    PointType* target;

    if (list == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyLinkedList(list)) {
        return STATUS_EMPTY;
    }

    if (list->size == 1) {
        return deleteFirstLinkedList(list, outItem);
    }

    previous = nodeAt(list, list->size - 2);
    target = previous->next;
    previous->next = NULL;
    list->size--;

    copyItem(target, outItem);
    free(target);

    return STATUS_SUCCESS;
}

STATUS deleteAtLinkedList(
    LinkedList* list,
    int position,
    PointType* outItem
) {
    PointType* previous;
    PointType* target;

    if (list == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyLinkedList(list)) {
        return STATUS_EMPTY;
    }

    if (position < 0 || position >= list->size) {
        return STATUS_OUT_OF_RANGE;
    }

    if (position == 0) {
        return deleteFirstLinkedList(list, outItem);
    }

    if (position == list->size - 1) {
        return deleteLastLinkedList(list, outItem);
    }

    previous = nodeAt(list, position - 1);
    target = previous->next;
    previous->next = target->next;
    list->size--;

    copyItem(target, outItem);
    free(target);

    return STATUS_SUCCESS;
}

STATUS getItemLinkedList(
    const LinkedList* list,
    int position,
    PointType* outItem
) {
    const PointType* node;

    if (list == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyLinkedList(list)) {
        return STATUS_EMPTY;
    }

    if (position < 0 || position >= list->size) {
        return STATUS_OUT_OF_RANGE;
    }

    node = constNodeAt(list, position);
    copyItem(node, outItem);

    return STATUS_SUCCESS;
}

STATUS replaceItemLinkedList(
    LinkedList* list,
    int position,
    PointType item
) {
    PointType* node;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyLinkedList(list)) {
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

STATUS printLinkedList(const LinkedList* list) {
    const PointType* current;

    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    printf("LinkedList:\n");
    printf("Size: %d\n", list->size);

    current = list->head;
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
