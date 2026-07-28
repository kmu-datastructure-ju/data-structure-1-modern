#include "LinkedDeque.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    LinkedDeque* deque = createLinkedDeque();
    elementDeque item;

    if (deque == NULL) {
        fprintf(stderr, "Failed to create linked deque.\n");
        return EXIT_FAILURE;
    }

    if (insertFrontLinkedDeque(deque, 20) != STATUS_SUCCESS ||
        insertFrontLinkedDeque(deque, 10) != STATUS_SUCCESS ||
        insertRearLinkedDeque(deque, 30) != STATUS_SUCCESS ||
        insertRearLinkedDeque(deque, 40) != STATUS_SUCCESS) {
        fprintf(stderr, "Insert failed.\n");
        destroyLinkedDeque(deque);
        return EXIT_FAILURE;
    }

    printLinkedDeque(deque);
    printf("Size: %d\n", sizeLinkedDeque(deque));

    if (peekFrontLinkedDeque(deque, &item) == STATUS_SUCCESS) {
        printf("Front item: %d\n", item);
    }

    if (peekRearLinkedDeque(deque, &item) == STATUS_SUCCESS) {
        printf("Rear item: %d\n", item);
    }

    if (deleteFrontLinkedDeque(deque, &item) == STATUS_SUCCESS) {
        printf("Deleted from front: %d\n", item);
    }

    if (deleteRearLinkedDeque(deque, &item) == STATUS_SUCCESS) {
        printf("Deleted from rear: %d\n", item);
    }

    printLinkedDeque(deque);
    clearLinkedDeque(deque);
    printf("Is empty: %d\n", emptyLinkedDeque(deque));

    if (deleteFrontLinkedDeque(deque, &item) == STATUS_EMPTY) {
        printf("Cannot delete from an empty deque.\n");
    }

    if (destroyLinkedDeque(deque) != STATUS_SUCCESS) {
        return EXIT_FAILURE;
    }

    deque = NULL;
    return EXIT_SUCCESS;
}
