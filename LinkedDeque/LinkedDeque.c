#include "LinkedDeque.h"

#include <stdio.h>
#include <stdlib.h>

static LinkedDequeNode* createNode(elementDeque item) {
    LinkedDequeNode* node = malloc(sizeof(*node));

    if (node == NULL) {
        return NULL;
    }

    node->prev = NULL;
    node->next = NULL;
    node->data = item;

    return node;
}

static void linkBetween(
    LinkedDequeNode* previous,
    LinkedDequeNode* next,
    LinkedDequeNode* node
) {
    node->prev = previous;
    node->next = next;
    previous->next = node;
    next->prev = node;
}

static void unlinkNode(LinkedDequeNode* node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

LinkedDeque* createLinkedDeque(void) {
    LinkedDeque* deque = malloc(sizeof(*deque));

    if (deque == NULL) {
        return NULL;
    }

    deque->head.prev = &deque->head;
    deque->head.next = &deque->head;
    deque->head.data = 0;
    deque->size = 0;

    return deque;
}

STATUS destroyLinkedDeque(LinkedDeque* deque) {
    STATUS status;

    if (deque == NULL) {
        return STATUS_NULL_POINTER;
    }

    status = clearLinkedDeque(deque);
    if (status != STATUS_SUCCESS) {
        return status;
    }

    free(deque);
    return STATUS_SUCCESS;
}

int emptyLinkedDeque(const LinkedDeque* deque) {
    if (deque == NULL) {
        return -1;
    }

    return deque->size == 0;
}

int fullLinkedDeque(const LinkedDeque* deque) {
    if (deque == NULL) {
        return -1;
    }

    return 0;
}

int sizeLinkedDeque(const LinkedDeque* deque) {
    if (deque == NULL) {
        return -1;
    }

    return deque->size;
}

STATUS insertFrontLinkedDeque(
    LinkedDeque* deque,
    elementDeque item
) {
    LinkedDequeNode* node;

    if (deque == NULL) {
        return STATUS_NULL_POINTER;
    }

    node = createNode(item);
    if (node == NULL) {
        return STATUS_MEMORY_ALLOCATION;
    }

    linkBetween(&deque->head, deque->head.next, node);
    deque->size++;

    return STATUS_SUCCESS;
}

STATUS insertRearLinkedDeque(
    LinkedDeque* deque,
    elementDeque item
) {
    LinkedDequeNode* node;

    if (deque == NULL) {
        return STATUS_NULL_POINTER;
    }

    node = createNode(item);
    if (node == NULL) {
        return STATUS_MEMORY_ALLOCATION;
    }

    linkBetween(deque->head.prev, &deque->head, node);
    deque->size++;

    return STATUS_SUCCESS;
}

STATUS deleteFrontLinkedDeque(
    LinkedDeque* deque,
    elementDeque* outItem
) {
    LinkedDequeNode* target;

    if (deque == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (deque->size == 0) {
        return STATUS_EMPTY;
    }

    target = deque->head.next;
    *outItem = target->data;
    unlinkNode(target);
    free(target);
    deque->size--;

    return STATUS_SUCCESS;
}

STATUS deleteRearLinkedDeque(
    LinkedDeque* deque,
    elementDeque* outItem
) {
    LinkedDequeNode* target;

    if (deque == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (deque->size == 0) {
        return STATUS_EMPTY;
    }

    target = deque->head.prev;
    *outItem = target->data;
    unlinkNode(target);
    free(target);
    deque->size--;

    return STATUS_SUCCESS;
}

STATUS peekFrontLinkedDeque(
    const LinkedDeque* deque,
    elementDeque* outItem
) {
    if (deque == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (deque->size == 0) {
        return STATUS_EMPTY;
    }

    *outItem = deque->head.next->data;
    return STATUS_SUCCESS;
}

STATUS peekRearLinkedDeque(
    const LinkedDeque* deque,
    elementDeque* outItem
) {
    if (deque == NULL || outItem == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (deque->size == 0) {
        return STATUS_EMPTY;
    }

    *outItem = deque->head.prev->data;
    return STATUS_SUCCESS;
}

STATUS clearLinkedDeque(LinkedDeque* deque) {
    LinkedDequeNode* current;

    if (deque == NULL) {
        return STATUS_NULL_POINTER;
    }

    current = deque->head.next;

    while (current != &deque->head) {
        LinkedDequeNode* next = current->next;
        free(current);
        current = next;
    }

    deque->head.prev = &deque->head;
    deque->head.next = &deque->head;
    deque->size = 0;

    return STATUS_SUCCESS;
}

STATUS printLinkedDeque(const LinkedDeque* deque) {
    const LinkedDequeNode* current;

    if (deque == NULL) {
        return STATUS_NULL_POINTER;
    }

    printf("Linked Deque:\n");
    printf("Size: %d\n", deque->size);
    printf("Front -> ");

    current = deque->head.next;
    while (current != &deque->head) {
        printf("%d", current->data);

        if (current->next != &deque->head) {
            printf(" <-> ");
        }

        current = current->next;
    }

    printf(" <- Rear\n");
    return STATUS_SUCCESS;
}
