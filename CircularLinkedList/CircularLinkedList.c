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

static const PointType* constNodeAt(const CLinkedList* list, int position) {
    const PointType* current = list->tail->next;

    for (int i = 0; i < position; i++) {
        current = current->next;
    }

    return current;
}

cLinkedListResult createCLinkedList(void) {
    cLinkedListResult result = { ERROR_NONE, NULL };
    CLinkedList* list = malloc(sizeof(*list));

    if (list == NULL) {
        result.error = ERROR_MEMORY_ALLOCATION;
        return result;
    }

    list->tail = NULL;
    list->size = 0;
    result.value = list;

    return result;
}

ERROR destroyCLinkedList(CLinkedList* list) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    ERROR error = initCLinkedList(list);
    if (error != ERROR_NONE) {
        return error;
    }

    free(list);
    return ERROR_NONE;
}

ERROR initCLinkedList(CLinkedList* list) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    if (list->size == 0) {
        list->tail = NULL;
        return ERROR_NONE;
    }

    PointType* current = list->tail->next;

    for (int i = 0; i < list->size; i++) {
        PointType* next = current->next;
        free(current);
        current = next;
    }

    list->tail = NULL;
    list->size = 0;

    return ERROR_NONE;
}

cLinkedListIntResult isEmptyCLinkedList(const CLinkedList* list) {
    cLinkedListIntResult result = { ERROR_NONE, 0 };

    if (list == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    result.value = (list->size == 0);
    return result;
}

cLinkedListIntResult sizeCLinkedList(const CLinkedList* list) {
    cLinkedListIntResult result = { ERROR_NONE, 0 };

    if (list == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    result.value = list->size;
    return result;
}

ERROR insertFirstCLinkedList(CLinkedList* list, PointType item) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    PointType* node = createNode(item);
    if (node == NULL) {
        return ERROR_MEMORY_ALLOCATION;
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
    return ERROR_NONE;
}

ERROR insertLastCLinkedList(CLinkedList* list, PointType item) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    ERROR error = insertFirstCLinkedList(list, item);
    if (error != ERROR_NONE) {
        return error;
    }

    list->tail = list->tail->next;
    return ERROR_NONE;
}

ERROR insertAtCLinkedList(
    CLinkedList* list,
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
        return insertFirstCLinkedList(list, item);
    }

    if (position == list->size) {
        return insertLastCLinkedList(list, item);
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

pointTypeResult deleteFirstCLinkedList(CLinkedList* list) {
    pointTypeResult result = { ERROR_NONE, {0, 0, NULL} };

    if (list == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    if (list->size == 0) {
        result.error = ERROR_EMPTY;
        return result;
    }

    PointType* target = list->tail->next;
    result.value.x = target->x;
    result.value.y = target->y;

    if (list->size == 1) {
        list->tail = NULL;
    }
    else {
        list->tail->next = target->next;
    }

    free(target);
    list->size--;

    return result;
}

pointTypeResult deleteLastCLinkedList(CLinkedList* list) {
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
        return deleteFirstCLinkedList(list);
    }

    PointType* previous = nodeAt(list, list->size - 2);
    PointType* target = list->tail;

    result.value.x = target->x;
    result.value.y = target->y;

    previous->next = target->next;
    list->tail = previous;

    free(target);
    list->size--;

    return result;
}

pointTypeResult deleteAtCLinkedList(CLinkedList* list, int position) {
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
        return deleteFirstCLinkedList(list);
    }

    if (position == list->size - 1) {
        return deleteLastCLinkedList(list);
    }

    PointType* previous = nodeAt(list, position - 1);
    PointType* target = previous->next;
    previous->next = target->next;

    result.value.x = target->x;
    result.value.y = target->y;

    free(target);
    list->size--;

    return result;
}

pointTypeResult getItemCLinkedList(const CLinkedList* list, int position) {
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

    return result;
}

ERROR replaceItemCLinkedList(
    CLinkedList* list,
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

ERROR printCLinkedList(const CLinkedList* list) {
    if (list == NULL) {
        return ERROR_NULL_POINTER;
    }

    printf("CLinkedList:\n");
    printf("Size: %d\n", list->size);

    if (list->size == 0) {
        return ERROR_NONE;
    }

    const PointType* current = list->tail->next;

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