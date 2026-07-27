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

static const PointType* constNodeAt(const LinkedList* list, int position) {
    const PointType* current = list->head;

    for (int i = 0; i < position; i++) {
        current = current->next;
    }

    return current;
}

linkedListResult createLinkedList(void) {
    linkedListResult result = { ERROR_NONE, NULL };
    LinkedList* list = malloc(sizeof(*list));

    if (list == NULL) {
        result.error = ERROR_MEMORY_ALLOCATION;
        return result;
    }

    list->head = NULL;
    list->size = 0;
    result.value = list;

    return result;
}

ERROR destroyLinkedList(LinkedList* list) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    ERROR error = initLinkedList(list);
    if (error != ERROR_NONE) {
        return error;
    }

    free(list);
    return ERROR_NONE;
}

ERROR initLinkedList(LinkedList* list) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    PointType* current = list->head;

    while (current != NULL) {
        PointType* next = current->next;
        free(current);
        current = next;
    }

    list->head = NULL;
    list->size = 0;

    return ERROR_NONE;
}

linkedListIntResult isEmptyLinkedList(const LinkedList* list) {
    linkedListIntResult result = { ERROR_NONE, 0 };

    if (list == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    result.value = (list->size == 0);
    return result;
}

linkedListIntResult sizeLinkedList(const LinkedList* list) {
    linkedListIntResult result = { ERROR_NONE, 0 };

    if (list == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    result.value = list->size;
    return result;
}

ERROR insertFirstLinkedList(LinkedList* list, PointType item) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    PointType* node = createNode(item);
    if (node == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }

    node->next = list->head;
    list->head = node;
    list->size++;

    return ERROR_NONE;
}

ERROR insertLastLinkedList(LinkedList* list, PointType item) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    if (list->size == 0) {
        return insertFirstLinkedList(list, item);
    }

    PointType* node = createNode(item);
    if (node == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }

    PointType* last = nodeAt(list, list->size - 1);
    last->next = node;
    list->size++;

    return ERROR_NONE;
}

ERROR insertAtLinkedList(LinkedList* list, int position, PointType item) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    if (position < 0 || position > list->size) {
        return ERROR_OUT_OF_RANGE;
    }

    if (position == 0) {
        return insertFirstLinkedList(list, item);
    }

    if (position == list->size) {
        return insertLastLinkedList(list, item);
    }

    PointType* node = createNode(item);
    if (node == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }

    PointType* previous = nodeAt(list, position - 1);
    node->next = previous->next;
    previous->next = node;
    list->size++;

    return ERROR_NONE;
}

ERROR insertItemLinkedList(
    LinkedList* list,
    PointType* previous,
    PointType item
) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    if (previous == NULL) {
        return insertFirstLinkedList(list, item);
    }

    PointType* current = list->head;
    while (current != NULL && current != previous) {
        current = current->next;
    }

    if (current == NULL) {
        return ERROR_NODE_NOT_FOUND;
    }

    PointType* node = createNode(item);
    if (node == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }

    node->next = previous->next;
    previous->next = node;
    list->size++;

    return ERROR_NONE;
}

pointTypeResult deleteFirstLinkedList(LinkedList* list) {
    pointTypeResult result = { ERROR_NONE, {0, 0, NULL} };

    if (list == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    if (list->size == 0) {
        result.error = ERROR_EMPTY;
        return result;
    }

    PointType* target = list->head;
    list->head = target->next;

    result.value.x = target->x;
    result.value.y = target->y;
    result.value.next = NULL;

    free(target);
    list->size--;

    return result;
}

pointTypeResult deleteLastLinkedList(LinkedList* list) {
    pointTypeResult result = { ERROR_NONE, {0, 0, NULL} };

    if (list == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    if (list->size == 0) {
        result.error = ERROR_EMPTY;
        return result;
    }

    if (list->size == 1) {
        return deleteFirstLinkedList(list);
    }

    PointType* previous = nodeAt(list, list->size - 2);
    PointType* target = previous->next;
    previous->next = NULL;

    result.value.x = target->x;
    result.value.y = target->y;
    result.value.next = NULL;

    free(target);
    list->size--;

    return result;
}

pointTypeResult deleteAtLinkedList(LinkedList* list, int position) {
    pointTypeResult result = { ERROR_NONE, {0, 0, NULL} };

    if (list == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    if (list->size == 0) {
        result.error = ERROR_EMPTY;
        return result;
    }

    if (position < 0 || position >= list->size) {
        result.error = ERROR_OUT_OF_RANGE;
        return result;
    }

    if (position == 0) {
        return deleteFirstLinkedList(list);
    }

    if (position == list->size - 1) {
        return deleteLastLinkedList(list);
    }

    PointType* previous = nodeAt(list, position - 1);
    PointType* target = previous->next;
    previous->next = target->next;

    result.value.x = target->x;
    result.value.y = target->y;
    result.value.next = NULL;

    free(target);
    list->size--;

    return result;
}

pointTypeResult getItemLinkedList(const LinkedList* list, int position) {
    pointTypeResult result = { ERROR_NONE, {0, 0, NULL} };

    if (list == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    if (position < 0 || position >= list->size) {
        result.error = ERROR_OUT_OF_RANGE;
        return result;
    }

    const PointType* node = constNodeAt(list, position);
    result.value.x = node->x;
    result.value.y = node->y;
    result.value.next = NULL;

    return result;
}

ERROR replaceItemLinkedList(
    LinkedList* list,
    int position,
    PointType item
) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    if (position < 0 || position >= list->size) {
        return ERROR_OUT_OF_RANGE;
    }

    PointType* node = nodeAt(list, position);
    node->x = item.x;
    node->y = item.y;

    return ERROR_NONE;
}

ERROR printLinkedList(const LinkedList* list) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    printf("LinkedList:\n");
    printf("Size: %d\n", list->size);

    const PointType* current = list->head;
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

    return ERROR_NONE;
}