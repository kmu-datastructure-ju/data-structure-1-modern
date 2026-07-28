#include "ArrayList.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static int isValidInsertPosition(const arrayList* al, int pos) {
    return pos >= 0 && pos <= al->size;
}

static int isValidItemPosition(const arrayList* al, int pos) {
    return pos >= 0 && pos < al->size;
}

arrayList* createArrayList(int capacity) {
    arrayList* al;

    if (capacity <= 0) {
        return NULL;
    }

    if ((size_t)capacity > SIZE_MAX / sizeof(elementArrayList)) {
        return NULL;
    }

    al = malloc(sizeof(arrayList));
    if (al == NULL) {
        return NULL;
    }

    al->data = malloc(sizeof(elementArrayList) * (size_t)capacity);
    if (al->data == NULL) {
        free(al);
        return NULL;
    }

    al->size = 0;
    al->capacity = capacity;

    return al;
}

STATUS destroyArrayList(arrayList* al) {
    if (al == NULL) {
        return STATUS_NULL_POINTER;
    }

    free(al->data);
    al->data = NULL;
    free(al);

    return STATUS_SUCCESS;
}

int isEmptyArrayList(const arrayList* al) {
    if (al == NULL) {
        return -1;
    }

    return al->size == 0;
}

int isFullArrayList(const arrayList* al) {
    if (al == NULL) {
        return -1;
    }

    return al->size == al->capacity;
}

int sizeArrayList(const arrayList* al) {
    if (al == NULL) {
        return -1;
    }

    return al->size;
}

int capacityArrayList(const arrayList* al) {
    if (al == NULL) {
        return -1;
    }

    return al->capacity;
}

STATUS insertArrayList(
    arrayList* al,
    int pos,
    elementArrayList item
) {
    if (al == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isFullArrayList(al)) {
        return STATUS_FULL;
    }

    if (!isValidInsertPosition(al, pos)) {
        return STATUS_OUT_OF_RANGE;
    }

    for (int i = al->size; i > pos; i--) {
        al->data[i] = al->data[i - 1];
    }

    al->data[pos] = item;
    al->size++;

    return STATUS_SUCCESS;
}

STATUS deleteArrayList(
    arrayList* al,
    int pos,
    elementArrayList* outItem
) {
    if (al == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyArrayList(al)) {
        return STATUS_EMPTY;
    }

    if (!isValidItemPosition(al, pos)) {
        return STATUS_OUT_OF_RANGE;
    }

    *outItem = al->data[pos];

    for (int i = pos; i < al->size - 1; i++) {
        al->data[i] = al->data[i + 1];
    }

    al->size--;

    return STATUS_SUCCESS;
}

STATUS clearArrayList(arrayList* al) {
    if (al == NULL) {
        return STATUS_NULL_POINTER;
    }

    al->size = 0;

    return STATUS_SUCCESS;
}

STATUS getItemArrayList(
    const arrayList* al,
    int pos,
    elementArrayList* outItem
) {
    if (al == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyArrayList(al)) {
        return STATUS_EMPTY;
    }

    if (!isValidItemPosition(al, pos)) {
        return STATUS_OUT_OF_RANGE;
    }

    *outItem = al->data[pos];

    return STATUS_SUCCESS;
}

STATUS replaceItemArrayList(
    arrayList* al,
    int pos,
    elementArrayList item
) {
    if (al == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (isEmptyArrayList(al)) {
        return STATUS_EMPTY;
    }

    if (!isValidItemPosition(al, pos)) {
        return STATUS_OUT_OF_RANGE;
    }

    al->data[pos] = item;

    return STATUS_SUCCESS;
}

STATUS printArrayList(const arrayList* al) {
    if (al == NULL) {
        return STATUS_NULL_POINTER;
    }

    printf("Array List: ");

    for (int i = 0; i < al->size; i++) {
        printf("%d", al->data[i]);

        if (i < al->size - 1) {
            printf(" ");
        }
    }

    printf("\n");

    return STATUS_SUCCESS;
}