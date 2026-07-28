#include "CircularLinkedList.h"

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
    CLinkedList* list = createCLinkedList();
    PointType item = {0, 0, NULL};
    STATUS status;

    if (list == NULL) {
        fprintf(stderr, "Failed to create list.\n");
        return EXIT_FAILURE;
    }

    insertFirstCLinkedList(list, (PointType){10, 10, NULL});
    insertLastCLinkedList(list, (PointType){30, 30, NULL});
    insertAtCLinkedList(list, 1, (PointType){20, 20, NULL});
    printCLinkedList(list);

    getItemCLinkedList(list, 1, &item);
    printf("Item at 1: (%d, %d)\n", item.x, item.y);

    replaceItemCLinkedList(list, 1, (PointType){25, 25, NULL});
    printCLinkedList(list);

    deleteFirstCLinkedList(list, &item);
    printf("Deleted first: (%d, %d)\n", item.x, item.y);

    deleteLastCLinkedList(list, &item);
    printf("Deleted last: (%d, %d)\n", item.x, item.y);

    printCLinkedList(list);
    printf("Size: %d\n", sizeCLinkedList(list));
    printf("Is empty: %d\n", isEmptyCLinkedList(list));

    clearCLinkedList(list);
    status = deleteFirstCLinkedList(list, &item);
    printf("Delete from empty list: %s\n", statusString(status));

    status = destroyCLinkedList(list);
    if (status != STATUS_SUCCESS) {
        fprintf(stderr, "destroy failed: %s\n", statusString(status));
        return EXIT_FAILURE;
    }

    list = NULL;
    return EXIT_SUCCESS;
}
