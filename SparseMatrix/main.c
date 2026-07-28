#include <stdio.h>
#include <stdlib.h>

#include "SparseMatrix.h"
#include "Status.h"

static int requireStatus(const char* operation, STATUS status) {
    if (status == STATUS_SUCCESS) {
        return 1;
    }

    fprintf(stderr, "%s failed: %s\n", operation, statusString(status));
    return 0;
}

int main(void) {
    SparseMatrix* first = createSparseMatrix(5, 5);
    SparseMatrix* second = createSparseMatrix(5, 5);
    SparseMatrix* sum = createSparseMatrix(5, 5);

    if (first == NULL || second == NULL || sum == NULL) {
        fprintf(stderr, "Failed to create sparse matrices.\n");
        if (first != NULL) {
            destroySparseMatrix(first);
        }
        if (second != NULL) {
            destroySparseMatrix(second);
        }
        if (sum != NULL) {
            destroySparseMatrix(sum);
        }
        return EXIT_FAILURE;
    }

    if (!requireStatus("set first", addElementSparseMatrix(first, 2, 1, 10)) ||
        !requireStatus("set first", addElementSparseMatrix(first, 3, 3, 15)) ||
        !requireStatus("set first", addElementSparseMatrix(first, 4, 1, 3)) ||
        !requireStatus("set second", addElementSparseMatrix(second, 2, 1, 10)) ||
        !requireStatus("set second", addElementSparseMatrix(second, 3, 4, 15)) ||
        !requireStatus("set second", addElementSparseMatrix(second, 4, 1, 3)) ||
        !requireStatus("print first", printSparseMatrix(first)) ||
        !requireStatus("print second", printSparseMatrix(second)) ||
        !requireStatus("add matrices", addSparseMatrix(first, second, sum)) ||
        !requireStatus("print sum", printSparseMatrix(sum))) {
        destroySparseMatrix(first);
        destroySparseMatrix(second);
        destroySparseMatrix(sum);
        return EXIT_FAILURE;
    }

    if (!requireStatus("destroy first", destroySparseMatrix(first)) ||
        !requireStatus("destroy second", destroySparseMatrix(second)) ||
        !requireStatus("destroy sum", destroySparseMatrix(sum))) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
