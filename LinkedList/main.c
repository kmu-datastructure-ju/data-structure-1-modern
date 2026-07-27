#include "LinkedList.h"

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
    linkedListResult createResult = createLinkedList();
    if (createResult.error != ERROR_NONE) {
        printf("createLinkedList failed.\n");
        return EXIT_FAILURE;
    }

    LinkedList* list = createResult.value;

    if (!checkError(insertFirstLinkedList(list, (PointType) { 10, 20, NULL }), "insertFirst")) {
        destroyLinkedList(list);
        return EXIT_FAILURE;
    }

    checkError(insertLastLinkedList(list, (PointType) { 30, 40, NULL }), "insertLast");
    checkError(insertAtLinkedList(list, 1, (PointType) { 50, 60, NULL }), "insertAt");
    printLinkedList(list);

    pointTypeResult item = getItemLinkedList(list, 1);
    if (item.error == ERROR_NONE) {
        printf("Item at index 1: (%d, %d)\n", item.value.x, item.value.y);
    }

    checkError(
        replaceItemLinkedList(list, 1, (PointType) { 70, 80, NULL }),
        "replaceItem"
    );

    pointTypeResult deleted = deleteAtLinkedList(list, 0);
    if (deleted.error == ERROR_NONE) {
        printf("Deleted: (%d, %d)\n", deleted.value.x, deleted.value.y);
    }

    printLinkedList(list);
    checkError(initLinkedList(list), "initLinkedList");

    linkedListIntResult emptyResult = isEmptyLinkedList(list);
    if (emptyResult.error == ERROR_NONE) {
        printf("Is empty: %s\n", emptyResult.value ? "yes" : "no");
    }

    checkError(destroyLinkedList(list), "destroyLinkedList");
    return EXIT_SUCCESS;
}