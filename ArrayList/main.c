#include <stdio.h>
#include <stdlib.h>

#include "ArrayList.h"

static const char* getErrorMessage(ERROR error) {
    switch (error) {
    case ERROR_NONE:
        return "No error";
    case ERROR_NULL_POINTER:
        return "Null pointer";
    case ERROR_INVALID_CAPACITY:
        return "Invalid capacity";
    case ERROR_MEMORY_ALLOCATION:
        return "Memory allocation failed";
    case ERROR_EMPTY:
        return "Array list is empty";
    case ERROR_FULL:
        return "Array list is full";
    case ERROR_OUT_OF_RANGE:
        return "Index is out of range";
    default:
        return "Unknown error";
    }
}

static int checkError(const char* operation, ERROR error) {
    if (error == ERROR_NONE) {
        return 1;
    }

    fprintf(
        stderr,
        "%s failed: %s\n",
        operation,
        getErrorMessage(error)
    );

    return 0;
}

int main(void) {
    arrayListResult createResult;
    arrayListIntResult intResult;
    elementArrayListResult elementResult;
    arrayList* list;
    ERROR error;

    createResult = createArrayList(5);
    if (!checkError("createArrayList", createResult.error)) {
        return EXIT_FAILURE;
    }

    list = createResult.value;

    error = insertArrayList(list, 0, 10);
    if (!checkError("insertArrayList", error)) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }

    error = insertArrayList(list, 1, 30);
    if (!checkError("insertArrayList", error)) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }

    error = insertArrayList(list, 1, 20);
    if (!checkError("insertArrayList", error)) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }

    if (!checkError("printArrayList", printArrayList(list))) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }

    intResult = sizeArrayList(list);
    if (!checkError("sizeArrayList", intResult.error)) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }
    printf("Size: %d\n", intResult.value);

    intResult = capacityArrayList(list);
    if (!checkError("capacityArrayList", intResult.error)) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }
    printf("Capacity: %d\n", intResult.value);

    elementResult = getItemArrayList(list, 1);
    if (!checkError("getItemArrayList", elementResult.error)) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }
    printf("Item at index 1: %d\n", elementResult.value);

    error = replaceItemArrayList(list, 1, 25);
    if (!checkError("replaceItemArrayList", error)) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }

    printf("After replacement:\n");
    if (!checkError("printArrayList", printArrayList(list))) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }

    elementResult = deleteArrayList(list, 0);
    if (!checkError("deleteArrayList", elementResult.error)) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }
    printf("Deleted item: %d\n", elementResult.value);

    printf("After deletion:\n");
    if (!checkError("printArrayList", printArrayList(list))) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }

    intResult = isEmptyArrayList(list);
    if (!checkError("isEmptyArrayList", intResult.error)) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }
    printf("Is empty: %s\n", intResult.value ? "yes" : "no");

    error = initArrayList(list);
    if (!checkError("initArrayList", error)) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }

    printf("After initialization:\n");
    if (!checkError("printArrayList", printArrayList(list))) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }

    error = destroyArrayList(list);
    if (!checkError("destroyArrayList", error)) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}