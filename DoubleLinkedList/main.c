#include "DoubleLinkedList.h"

#include <stdio.h>
#include <stdlib.h>

static const char* statusString(STATUS status) {
    switch (status) {
    case STATUS_SUCCESS:
        return "success";
    case STATUS_NULL_POINTER:
        return "null pointer";
    case STATUS_MEMORY_ALLOCATION_FAILED:
        return "memory allocation failed";
    case STATUS_EMPTY:
        return "list is empty";
    case STATUS_OUT_OF_RANGE:
        return "position out of range";
    default:
        return "unknown status";
    }
}

int main(void) {
    DLinkedList* list = createDLinkedList();
    PointType item = {0, 0, NULL, NULL};
    STATUS status;

    if (list == NULL) {
        fprintf(stderr, "Failed to create list.\n");
        return EXIT_FAILURE;
    }

    insertFirstDLinkedList(list, (PointType){10, 10, NULL, NULL});
    insertLastDLinkedList(list, (PointType){30, 30, NULL, NULL});
    insertAtDLinkedList(list, 1, (PointType){20, 20, NULL, NULL});
    printDLinkedList(list);
    printReverseDLinkedList(list);

    getItemDLinkedList(list, 1, &item);
    printf("Item at 1: (%d, %d)\n", item.x, item.y);

    replaceItemDLinkedList(list, 1, (PointType){25, 25, NULL, NULL});
    printDLinkedList(list);

    deleteFirstDLinkedList(list, &item);
    printf("Deleted first: (%d, %d)\n", item.x, item.y);

    deleteLastDLinkedList(list, &item);
    printf("Deleted last: (%d, %d)\n", item.x, item.y);

    printDLinkedList(list);
    printf("Size: %d\n", sizeDLinkedList(list));
    printf("Is empty: %d\n", isEmptyDLinkedList(list));

    clearDLinkedList(list);
    status = deleteFirstDLinkedList(list, &item);
    printf("Delete from empty list: %s\n", statusString(status));

    status = destroyDLinkedList(list);
    if (status != STATUS_SUCCESS) {
        fprintf(stderr, "destroy failed: %s\n", statusString(status));
        return EXIT_FAILURE;
    }

    list = NULL;
    return EXIT_SUCCESS;
}
