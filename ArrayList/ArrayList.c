#include "ArrayList.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static arrayListIntResult makeIntResult(ERROR error, int value) {
    arrayListIntResult result;

    result.error = error;
    result.value = value;

    return result;
}

static elementArrayListResult makeElementResult(
    ERROR error,
    elementArrayList value
) {
    elementArrayListResult result;

    result.error = error;
    result.value = value;

    return result;
}

arrayListResult createArrayList(int capacity) {
    arrayListResult result;
    arrayList* al;

    result.error = ERROR_NONE;
    result.value = NULL;

    if (capacity <= 0) {
        result.error = ERROR_INVALID_CAPACITY;
        return result;
    }

    if ((size_t)capacity > SIZE_MAX / sizeof(elementArrayList)) {
        result.error = ERROR_INVALID_CAPACITY;
        return result;
    }

    al = malloc(sizeof(arrayList));
    if (al == NULL) {
        result.error = ERROR_MEMORY_ALLOCATION;
        return result;
    }

    al->data = malloc(sizeof(elementArrayList) * (size_t)capacity);
    if (al->data == NULL) {
        free(al);
        result.error = ERROR_MEMORY_ALLOCATION;
        return result;
    }

    al->size = 0;
    al->capacity = capacity;
    result.value = al;

    return result;
}

ERROR destroyArrayList(arrayList* al) {
    if (al == NULL) {
        return ERROR_NULL_POINTER;
    }

    free(al->data);
    al->data = NULL;
    free(al);

    return ERROR_NONE;
}

arrayListIntResult isEmptyArrayList(const arrayList* al) {
    if (al == NULL) {
        return makeIntResult(ERROR_NULL_POINTER, 0);
    }

    return makeIntResult(ERROR_NONE, al->size == 0);
}

arrayListIntResult isFullArrayList(const arrayList* al) {
    if (al == NULL) {
        return makeIntResult(ERROR_NULL_POINTER, 0);
    }

    return makeIntResult(ERROR_NONE, al->size == al->capacity);
}

arrayListIntResult sizeArrayList(const arrayList* al) {
    if (al == NULL) {
        return makeIntResult(ERROR_NULL_POINTER, 0);
    }

    return makeIntResult(ERROR_NONE, al->size);
}

arrayListIntResult capacityArrayList(const arrayList* al) {
    if (al == NULL) {
        return makeIntResult(ERROR_NULL_POINTER, 0);
    }

    return makeIntResult(ERROR_NONE, al->capacity);
}

ERROR insertArrayList(
    arrayList* al,
    int pos,
    elementArrayList item
) {
    if (al == NULL) {
        return ERROR_NULL_POINTER;
    }

    if (al->size >= al->capacity) {
        return ERROR_FULL;
    }

    if (pos < 0 || pos > al->size) {
        return ERROR_OUT_OF_RANGE;
    }

    for (int i = al->size; i > pos; i--) {
        al->data[i] = al->data[i - 1];
    }

    al->data[pos] = item;
    al->size++;

    return ERROR_NONE;
}

elementArrayListResult deleteArrayList(arrayList* al, int pos) {
    elementArrayList item;

    if (al == NULL) {
        return makeElementResult(ERROR_NULL_POINTER, 0);
    }

    if (al->size == 0) {
        return makeElementResult(ERROR_EMPTY, 0);
    }

    if (pos < 0 || pos >= al->size) {
        return makeElementResult(ERROR_OUT_OF_RANGE, 0);
    }

    item = al->data[pos];

    for (int i = pos; i < al->size - 1; i++) {
        al->data[i] = al->data[i + 1];
    }

    al->size--;

    return makeElementResult(ERROR_NONE, item);
}

ERROR initArrayList(arrayList* al) {
    if (al == NULL) {
        return ERROR_NULL_POINTER;
    }

    al->size = 0;

    return ERROR_NONE;
}

elementArrayListResult getItemArrayList(
    const arrayList* al,
    int pos
) {
    if (al == NULL) {
        return makeElementResult(ERROR_NULL_POINTER, 0);
    }

    if (al->size == 0) {
        return makeElementResult(ERROR_EMPTY, 0);
    }

    if (pos < 0 || pos >= al->size) {
        return makeElementResult(ERROR_OUT_OF_RANGE, 0);
    }

    return makeElementResult(ERROR_NONE, al->data[pos]);
}

ERROR replaceItemArrayList(
    arrayList* al,
    int pos,
    elementArrayList item
) {
    if (al == NULL) {
        return ERROR_NULL_POINTER;
    }

    if (al->size == 0) {
        return ERROR_EMPTY;
    }

    if (pos < 0 || pos >= al->size) {
        return ERROR_OUT_OF_RANGE;
    }

    al->data[pos] = item;

    return ERROR_NONE;
}

ERROR printArrayList(const arrayList* al) {
    if (al == NULL) {
        return ERROR_NULL_POINTER;
    }

    printf("Array List: ");

    for (int i = 0; i < al->size; i++) {
        printf("%d", al->data[i]);

        if (i < al->size - 1) {
            printf(" ");
        }
    }

    printf("\n");

    return ERROR_NONE;
}