#include "CircularLinkedList.h"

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
    cLinkedListResult createResult = createCLinkedList();
    if (createResult.error != ERROR_NONE) {
        printf("createCLinkedList failed.\n");
        return EXIT_FAILURE;
    }

    CLinkedList* list = createResult.value;

    checkError(insertFirstCLinkedList(list, (PointType) { 10, 20, NULL }), "insertFirst");
    checkError(insertLastCLinkedList(list, (PointType) { 30, 40, NULL }), "insertLast");
    checkError(insertAtCLinkedList(list, 1, (PointType) { 50, 60, NULL }), "insertAt");
    printCLinkedList(list);

    pointTypeResult deleted = deleteLastCLinkedList(list);
    if (deleted.error == ERROR_NONE) {
        printf("Deleted last: (%d, %d)\n", deleted.value.x, deleted.value.y);
    }

    checkError(
        replaceItemCLinkedList(list, 0, (PointType) { 70, 80, NULL }),
        "replaceItem"
    );
    printCLinkedList(list);

    checkError(initCLinkedList(list), "initCLinkedList");
    cLinkedListIntResult emptyResult = isEmptyCLinkedList(list);
    if (emptyResult.error == ERROR_NONE) {
        printf("Is empty: %s\n", emptyResult.value ? "yes" : "no");
    }

    checkError(destroyCLinkedList(list), "destroyCLinkedList");
    return EXIT_SUCCESS;
}