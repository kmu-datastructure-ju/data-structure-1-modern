#include "DoubleLinkedList.h"

#include <stdio.h>
#include <stdlib.h>

static int checkError(ERROR error, const char* operation) {
    if (error == ERROR_NONE) {
        return 1;
    }

    printf("%s failed with error code %d.\n", operation, error);
    return 0;
}

int main(void) {
    dLinkedListResult createResult = createDLinkedList();
    if (createResult.error != ERROR_NONE) {
        printf("createDLinkedList failed.\n");
        return EXIT_FAILURE;
    }

    DLinkedList* list = createResult.value;

    checkError(
        insertFirstDLinkedList(list, (PointType) { 10, 20, NULL, NULL }),
        "insertFirst"
    );
    checkError(
        insertLastDLinkedList(list, (PointType) { 30, 40, NULL, NULL }),
        "insertLast"
    );
    checkError(
        insertAtDLinkedList(list, 1, (PointType) { 50, 60, NULL, NULL }),
        "insertAt"
    );

    printDLinkedList(list);
    printReverseDLinkedList(list);

    pointTypeResult deleted = deleteAtDLinkedList(list, 1);
    if (deleted.error == ERROR_NONE) {
        printf("Deleted: (%d, %d)\n", deleted.value.x, deleted.value.y);
    }

    checkError(
        replaceItemDLinkedList(list, 0, (PointType) { 70, 80, NULL, NULL }),
        "replaceItem"
    );
    printDLinkedList(list);

    checkError(initDLinkedList(list), "initDLinkedList");
    dLinkedListIntResult emptyResult = isEmptyDLinkedList(list);
    if (emptyResult.error == ERROR_NONE) {
        printf("Is empty: %s\n", emptyResult.value ? "yes" : "no");
    }

    checkError(destroyDLinkedList(list), "destroyDLinkedList");
    return EXIT_SUCCESS;
}