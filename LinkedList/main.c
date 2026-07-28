#include "LinkedList.h"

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
    case STATUS_NODE_NOT_FOUND:
        return "node not found";
    default:
        return "unknown status";
    }
}

int main(void) {
    LinkedList* list = createLinkedList();
    PointType item = {0, 0, NULL};
    STATUS status;

    if (list == NULL) {
        fprintf(stderr, "Failed to create list.\n");
        return EXIT_FAILURE;
    }

    insertFirstLinkedList(list, (PointType){10, 10, NULL});
    insertLastLinkedList(list, (PointType){30, 30, NULL});
    insertAtLinkedList(list, 1, (PointType){20, 20, NULL});
    printLinkedList(list);

    status = getItemLinkedList(list, 1, &item);
    if (status == STATUS_SUCCESS) {
        printf("Item at 1: (%d, %d)\n", item.x, item.y);
    }

    replaceItemLinkedList(list, 1, (PointType){25, 25, NULL});
    printLinkedList(list);

    deleteFirstLinkedList(list, &item);
    printf("Deleted first: (%d, %d)\n", item.x, item.y);

    deleteLastLinkedList(list, &item);
    printf("Deleted last: (%d, %d)\n", item.x, item.y);

    printLinkedList(list);
    printf("Size: %d\n", sizeLinkedList(list));
    printf("Is empty: %d\n", isEmptyLinkedList(list));

    clearLinkedList(list);
    status = deleteFirstLinkedList(list, &item);
    printf("Delete from empty list: %s\n", statusString(status));

    status = destroyLinkedList(list);
    if (status != STATUS_SUCCESS) {
        fprintf(stderr, "destroy failed: %s\n", statusString(status));
        return EXIT_FAILURE;
    }

    list = NULL;
    return EXIT_SUCCESS;
}
