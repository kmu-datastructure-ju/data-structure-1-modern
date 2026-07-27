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

    PointType* current = list->head.prev;
    for (int i = list->size - 1; i > position; i--) {
        current = current->prev;
    }
    return current;
}

static const PointType* constNodeAt(const DLinkedList* list, int position) {
    if (position < list->size / 2) {
        const PointType* current = list->head.next;
        for (int i = 0; i < position; i++) {
            current = current->next;
        }
        return current;
    }

    const PointType* current = list->head.prev;
    for (int i = list->size - 1; i > position; i--) {
        current = current->prev;
    }
    return current;
}

static void linkBetween(PointType* previous, PointType* next, PointType* node) {
    node->prev = previous;
    node->next = next;
    previous->next = node;
    next->prev = node;
}

static pointTypeResult removeNode(DLinkedList* list, PointType* target) {
    pointTypeResult result = { ERROR_NONE, {0, 0, NULL, NULL} };

    target->prev->next = target->next;
    target->next->prev = target->prev;

    result.value.x = target->x;
    result.value.y = target->y;
    result.value.prev = NULL;
    result.value.next = NULL;

    free(target);
    list->size--;

    return result;
}

dLinkedListResult createDLinkedList(void) {
    dLinkedListResult result = { ERROR_NONE, NULL };
    DLinkedList* list = malloc(sizeof(*list));

    if (list == NULL) {
        result.error = ERROR_MEMORY_ALLOCATION;
        return result;
    }

    list->head.x = 0;
    list->head.y = 0;
    list->head.prev = &list->head;
    list->head.next = &list->head;
    list->size = 0;
    result.value = list;

    return result;
}

ERROR destroyDLinkedList(DLinkedList* list) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    ERROR error = initDLinkedList(list);
    if (error != ERROR_NONE) {
        return error;
    }

    free(list);
    return ERROR_NONE;
}

ERROR initDLinkedList(DLinkedList* list) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    PointType* current = list->head.next;

    while (current != &list->head) {
        PointType* next = current->next;
        free(current);
        current = next;
    }

    list->head.prev = &list->head;
    list->head.next = &list->head;
    list->size = 0;

    return ERROR_NONE;
}

dLinkedListIntResult isEmptyDLinkedList(const DLinkedList* list) {
    dLinkedListIntResult result = { ERROR_NONE, 0 };

    if (list == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    result.value = (list->size == 0);
    return result;
}

dLinkedListIntResult sizeDLinkedList(const DLinkedList* list) {
    dLinkedListIntResult result = { ERROR_NONE, 0 };

    if (list == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    result.value = list->size;
    return result;
}

ERROR insertFirstDLinkedList(DLinkedList* list, PointType item) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    PointType* node = createNode(item);
    if (node == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }

    linkBetween(&list->head, list->head.next, node);
    list->size++;

    return ERROR_NONE;
}

ERROR insertLastDLinkedList(DLinkedList* list, PointType item) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    PointType* node = createNode(item);
    if (node == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }

    linkBetween(list->head.prev, &list->head, node);
    list->size++;

    return ERROR_NONE;
}

ERROR insertAtDLinkedList(
    DLinkedList* list,
    int position,
    PointType item
) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    if (position < 0 || position > list->size) {
        return ERROR_OUT_OF_RANGE;
    }

    if (position == 0) {
        return insertFirstDLinkedList(list, item);
    }

    if (position == list->size) {
        return insertLastDLinkedList(list, item);
    }

    PointType* next = nodeAt(list, position);
    PointType* node = createNode(item);
    if (node == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }

    linkBetween(next->prev, next, node);
    list->size++;

    return ERROR_NONE;
}

pointTypeResult deleteFirstDLinkedList(DLinkedList* list) {
    pointTypeResult result = { ERROR_NONE, {0, 0, NULL, NULL} };

    if (list == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    if (list->size == 0) {
        result.error = ERROR_EMPTY;
        return result;
    }

    return removeNode(list, list->head.next);
}

pointTypeResult deleteLastDLinkedList(DLinkedList* list) {
    pointTypeResult result = { ERROR_NONE, {0, 0, NULL, NULL} };

    if (list == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    if (list->size == 0) {
        result.error = ERROR_EMPTY;
        return result;
    }

    return removeNode(list, list->head.prev);
}

pointTypeResult deleteAtDLinkedList(DLinkedList* list, int position) {
    pointTypeResult result = { ERROR_NONE, {0, 0, NULL, NULL} };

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

    return removeNode(list, nodeAt(list, position));
}

pointTypeResult getItemDLinkedList(const DLinkedList* list, int position) {
    pointTypeResult result = { ERROR_NONE, {0, 0, NULL, NULL} };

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

    return result;
}

ERROR replaceItemDLinkedList(
    DLinkedList* list,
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

ERROR printDLinkedList(const DLinkedList* list) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    printf("DLinkedList (forward):\n");
    printf("Size: %d\n", list->size);

    const PointType* current = list->head.next;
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

    return ERROR_NONE;
}

ERROR printReverseDLinkedList(const DLinkedList* list) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    printf("DLinkedList (reverse):\n");
    printf("Size: %d\n", list->size);

    const PointType* current = list->head.prev;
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

    return ERROR_NONE;
}