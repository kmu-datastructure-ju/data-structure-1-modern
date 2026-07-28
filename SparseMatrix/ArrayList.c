#include "ArrayList.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static int isValidElementPosition(const ArrayList* list, int position) {
    return position >= 0 && position < list->size;
}

ArrayList* createArrayList(int capacity) {
    ArrayList* list;

    if (capacity <= 0) {
        return NULL;
    }

    if ((size_t)capacity > SIZE_MAX / sizeof(elementArrayList)) {
        return NULL;
    }

    list = malloc(sizeof(*list));
    if (list == NULL) {
        return NULL;
    }

    list->data = malloc(sizeof(*list->data) * (size_t)capacity);
    if (list->data == NULL) {
        free(list);
        return NULL;
    }

    list->size = 0;
    list->capacity = capacity;
    return list;
}

STATUS destroyArrayList(ArrayList* list) {
    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    free(list->data);
    list->data = NULL;
    free(list);
    return STATUS_SUCCESS;
}

int isEmptyArrayList(const ArrayList* list) {
    return list == NULL ? -1 : list->size == 0;
}

int isFullArrayList(const ArrayList* list) {
    return list == NULL ? -1 : list->size == list->capacity;
}

int sizeArrayList(const ArrayList* list) {
    return list == NULL ? -1 : list->size;
}

int capacityArrayList(const ArrayList* list) {
    return list == NULL ? -1 : list->capacity;
}

STATUS insertArrayList(
    ArrayList* list,
    int position,
    elementArrayList item
) {
    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (position < 0 || position > list->size) {
        return STATUS_OUT_OF_RANGE;
    }

    if (list->size == list->capacity) {
        return STATUS_FULL;
    }

    for (int i = list->size; i > position; i--) {
        list->data[i] = list->data[i - 1];
    }

    list->data[position] = item;
    list->size++;
    return STATUS_SUCCESS;
}

STATUS deleteArrayList(
    ArrayList* list,
    int position,
    elementArrayList* outItem
) {
    if (list == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (list->size == 0) {
        return STATUS_EMPTY;
    }

    if (!isValidElementPosition(list, position)) {
        return STATUS_OUT_OF_RANGE;
    }

    *outItem = list->data[position];
    for (int i = position; i < list->size - 1; i++) {
        list->data[i] = list->data[i + 1];
    }

    list->size--;
    return STATUS_SUCCESS;
}

STATUS getItemArrayList(
    const ArrayList* list,
    int position,
    elementArrayList* outItem
) {
    if (list == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (list->size == 0) {
        return STATUS_EMPTY;
    }

    if (!isValidElementPosition(list, position)) {
        return STATUS_OUT_OF_RANGE;
    }

    *outItem = list->data[position];
    return STATUS_SUCCESS;
}

STATUS replaceItemArrayList(
    ArrayList* list,
    int position,
    elementArrayList item
) {
    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (list->size == 0) {
        return STATUS_EMPTY;
    }

    if (!isValidElementPosition(list, position)) {
        return STATUS_OUT_OF_RANGE;
    }

    list->data[position] = item;
    return STATUS_SUCCESS;
}

STATUS clearArrayList(ArrayList* list) {
    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    list->size = 0;
    return STATUS_SUCCESS;
}

STATUS printArrayList(const ArrayList* list) {
    if (list == NULL) {
        return STATUS_NULL_POINTER;
    }

    printf("Sparse entries: ");
    for (int i = 0; i < list->size; i++) {
        printf(
            "(%d, %d, %d)",
            list->data[i].row,
            list->data[i].col,
            list->data[i].value
        );
        if (i < list->size - 1) {
            printf(" ");
        }
    }
    printf("\n");

    return STATUS_SUCCESS;
}
