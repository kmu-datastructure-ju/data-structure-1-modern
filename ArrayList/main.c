#include "ArrayList.h"

#include <stdio.h>
#include <stdlib.h>

static const char* statusToString(STATUS status) {
    switch (status) {
    case STATUS_SUCCESS:
        return "success";
    case STATUS_NULL_POINTER:
        return "null pointer";
    case STATUS_INVALID_CAPACITY:
        return "invalid capacity";
    case STATUS_MEMORY_ALLOCATION:
        return "memory allocation failure";
    case STATUS_EMPTY:
        return "empty list";
    case STATUS_FULL:
        return "full list";
    case STATUS_OUT_OF_RANGE:
        return "position out of range";
    default:
        return "unknown status";
    }
}

static int checkStatus(const char* operation, STATUS status) {
    if (status == STATUS_SUCCESS) {
        return 1;
    }

    printf("%s failed: %s\n", operation, statusToString(status));
    return 0;
}

int main(void) {
    arrayList* list = createArrayList(5);
    elementArrayList item;
    STATUS status;

    if (list == NULL) {
        printf("createArrayList failed.\n");
        return EXIT_FAILURE;
    }

    status = insertArrayList(list, 0, 10);
    if (!checkStatus("insert 10", status)) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }

    status = insertArrayList(list, 1, 30);
    if (!checkStatus("insert 30", status)) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }

    status = insertArrayList(list, 1, 20);
    if (!checkStatus("insert 20", status)) {
        destroyArrayList(list);
        return EXIT_FAILURE;
    }

    checkStatus("print", printArrayList(list));

    printf("Size: %d\n", sizeArrayList(list));
    printf("Capacity: %d\n", capacityArrayList(list));
    printf("Is empty: %d\n", isEmptyArrayList(list));
    printf("Is full: %d\n", isFullArrayList(list));

    status = getItemArrayList(list, 1, &item);
    if (checkStatus("get index 1", status)) {
        printf("Item at index 1: %d\n", item);
    }

    status = replaceItemArrayList(list, 1, 25);
    if (checkStatus("replace index 1", status)) {
        checkStatus("print", printArrayList(list));
    }

    status = deleteArrayList(list, 0, &item);
    if (checkStatus("delete index 0", status)) {
        printf("Deleted item: %d\n", item);
        checkStatus("print", printArrayList(list));
    }

    status = getItemArrayList(list, 99, &item);
    checkStatus("get index 99", status);

    status = clearArrayList(list);
    if (checkStatus("clear", status)) {
        checkStatus("print", printArrayList(list));
        printf("Is empty after clear: %d\n", isEmptyArrayList(list));
    }

    status = destroyArrayList(list);
    if (!checkStatus("destroy", status)) {
        return EXIT_FAILURE;
    }
    list = NULL;

    return EXIT_SUCCESS;
}