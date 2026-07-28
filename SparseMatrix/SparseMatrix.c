#include "SparseMatrix.h"

#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static int isValidCoordinate(
    const SparseMatrix* matrix,
    int row,
    int col
) {
    return row >= 0 && row < matrix->rows &&
        col >= 0 && col < matrix->cols;
}

static int compareCoordinate(
    const SparseEntry* entry,
    int row,
    int col
) {
    if (entry->row != row) {
        return entry->row < row ? -1 : 1;
    }

    if (entry->col != col) {
        return entry->col < col ? -1 : 1;
    }

    return 0;
}

static STATUS findEntry(
    const SparseMatrix* matrix,
    int row,
    int col,
    int* outPosition,
    int* outFound
) {
    int size;

    if (matrix == NULL || outPosition == NULL || outFound == NULL) {
        return STATUS_NULL_POINTER;
    }

    size = sizeArrayList(matrix->entries);
    *outFound = 0;
    *outPosition = size;

    for (int i = 0; i < size; i++) {
        SparseEntry entry;
        int comparison;
        STATUS status = getItemArrayList(matrix->entries, i, &entry);

        if (status != STATUS_SUCCESS) {
            return status;
        }

        comparison = compareCoordinate(&entry, row, col);
        if (comparison == 0) {
            *outPosition = i;
            *outFound = 1;
            return STATUS_SUCCESS;
        }

        if (comparison > 0) {
            *outPosition = i;
            return STATUS_SUCCESS;
        }
    }

    return STATUS_SUCCESS;
}

static int addWouldOverflow(int left, int right) {
    return (right > 0 && left > INT_MAX - right) ||
        (right < 0 && left < INT_MIN - right);
}

SparseMatrix* createSparseMatrix(int rows, int cols) {
    SparseMatrix* matrix;
    size_t capacity;

    if (rows <= 0 || cols <= 0) {
        return NULL;
    }

    if ((size_t)rows > SIZE_MAX / (size_t)cols) {
        return NULL;
    }

    capacity = (size_t)rows * (size_t)cols;
    if (capacity > (size_t)INT_MAX) {
        return NULL;
    }

    matrix = malloc(sizeof(*matrix));
    if (matrix == NULL) {
        return NULL;
    }

    matrix->entries = createArrayList((int)capacity);
    if (matrix->entries == NULL) {
        free(matrix);
        return NULL;
    }

    matrix->rows = rows;
    matrix->cols = cols;
    return matrix;
}

STATUS destroySparseMatrix(SparseMatrix* matrix) {
    STATUS status;

    if (matrix == NULL) {
        return STATUS_NULL_POINTER;
    }

    status = destroyArrayList(matrix->entries);
    if (status != STATUS_SUCCESS) {
        return status;
    }

    matrix->entries = NULL;
    free(matrix);
    return STATUS_SUCCESS;
}

STATUS clearSparseMatrix(SparseMatrix* matrix) {
    if (matrix == NULL) {
        return STATUS_NULL_POINTER;
    }

    return clearArrayList(matrix->entries);
}

int rowCountSparseMatrix(const SparseMatrix* matrix) {
    return matrix == NULL ? -1 : matrix->rows;
}

int columnCountSparseMatrix(const SparseMatrix* matrix) {
    return matrix == NULL ? -1 : matrix->cols;
}

int nonZeroCountSparseMatrix(const SparseMatrix* matrix) {
    return matrix == NULL ? -1 : sizeArrayList(matrix->entries);
}

STATUS setElementSparseMatrix(
    SparseMatrix* matrix,
    int row,
    int col,
    int value
) {
    int position;
    int found;
    STATUS status;

    if (matrix == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (!isValidCoordinate(matrix, row, col)) {
        return STATUS_OUT_OF_RANGE;
    }

    status = findEntry(matrix, row, col, &position, &found);
    if (status != STATUS_SUCCESS) {
        return status;
    }

    if (found) {
        if (value == 0) {
            SparseEntry removed;
            return deleteArrayList(matrix->entries, position, &removed);
        }

        return replaceItemArrayList(
            matrix->entries,
            position,
            (SparseEntry){row, col, value}
        );
    }

    if (value == 0) {
        return STATUS_SUCCESS;
    }

    return insertArrayList(
        matrix->entries,
        position,
        (SparseEntry){row, col, value}
    );
}

STATUS addElementSparseMatrix(
    SparseMatrix* matrix,
    int row,
    int col,
    int value
) {
    return setElementSparseMatrix(matrix, row, col, value);
}

STATUS getElementSparseMatrix(
    const SparseMatrix* matrix,
    int row,
    int col,
    int* outValue
) {
    int position;
    int found;
    STATUS status;

    if (matrix == NULL || outValue == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (!isValidCoordinate(matrix, row, col)) {
        return STATUS_OUT_OF_RANGE;
    }

    status = findEntry(matrix, row, col, &position, &found);
    if (status != STATUS_SUCCESS) {
        return status;
    }

    if (!found) {
        *outValue = 0;
        return STATUS_SUCCESS;
    }

    {
        SparseEntry entry;
        status = getItemArrayList(matrix->entries, position, &entry);
        if (status != STATUS_SUCCESS) {
            return status;
        }
        *outValue = entry.value;
    }

    return STATUS_SUCCESS;
}

STATUS addSparseMatrix(
    const SparseMatrix* left,
    const SparseMatrix* right,
    SparseMatrix* result
) {
    int leftSize;
    int rightSize;
    int i = 0;
    int j = 0;
    STATUS status;

    if (left == NULL || right == NULL || result == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (result == left || result == right) {
        return STATUS_INVALID_ARGUMENT;
    }

    if (left->rows != right->rows || left->cols != right->cols ||
        result->rows != left->rows || result->cols != left->cols) {
        return STATUS_DIMENSION_MISMATCH;
    }

    leftSize = sizeArrayList(left->entries);
    rightSize = sizeArrayList(right->entries);

    /* Validate all overlapping additions before modifying result. */
    while (i < leftSize && j < rightSize) {
        SparseEntry leftEntry;
        SparseEntry rightEntry;
        int comparison;

        status = getItemArrayList(left->entries, i, &leftEntry);
        if (status != STATUS_SUCCESS) {
            return status;
        }

        status = getItemArrayList(right->entries, j, &rightEntry);
        if (status != STATUS_SUCCESS) {
            return status;
        }

        comparison = compareCoordinate(
            &leftEntry,
            rightEntry.row,
            rightEntry.col
        );

        if (comparison == 0) {
            if (addWouldOverflow(leftEntry.value, rightEntry.value)) {
                return STATUS_ARITHMETIC_OVERFLOW;
            }
            i++;
            j++;
        }
        else if (comparison < 0) {
            i++;
        }
        else {
            j++;
        }
    }

    status = clearSparseMatrix(result);
    if (status != STATUS_SUCCESS) {
        return status;
    }

    i = 0;
    j = 0;

    while (i < leftSize || j < rightSize) {
        SparseEntry entry;

        if (i >= leftSize) {
            status = getItemArrayList(right->entries, j++, &entry);
        }
        else if (j >= rightSize) {
            status = getItemArrayList(left->entries, i++, &entry);
        }
        else {
            SparseEntry leftEntry;
            SparseEntry rightEntry;
            int comparison;

            status = getItemArrayList(left->entries, i, &leftEntry);
            if (status != STATUS_SUCCESS) {
                return status;
            }

            status = getItemArrayList(right->entries, j, &rightEntry);
            if (status != STATUS_SUCCESS) {
                return status;
            }

            comparison = compareCoordinate(
                &leftEntry,
                rightEntry.row,
                rightEntry.col
            );

            if (comparison < 0) {
                entry = leftEntry;
                i++;
            }
            else if (comparison > 0) {
                entry = rightEntry;
                j++;
            }
            else {
                entry.row = leftEntry.row;
                entry.col = leftEntry.col;
                entry.value = leftEntry.value + rightEntry.value;
                i++;
                j++;
            }
        }

        if (status != STATUS_SUCCESS) {
            return status;
        }

        if (entry.value != 0) {
            status = insertArrayList(
                result->entries,
                sizeArrayList(result->entries),
                entry
            );
            if (status != STATUS_SUCCESS) {
                return status;
            }
        }
    }

    return STATUS_SUCCESS;
}

STATUS printSparseMatrix(const SparseMatrix* matrix) {
    int entryIndex = 0;
    int entryCount;
    SparseEntry current = {0, 0, 0};
    int hasCurrent = 0;

    if (matrix == NULL) {
        return STATUS_NULL_POINTER;
    }

    entryCount = sizeArrayList(matrix->entries);
    if (entryCount > 0) {
        STATUS status = getItemArrayList(matrix->entries, 0, &current);
        if (status != STATUS_SUCCESS) {
            return status;
        }
        hasCurrent = 1;
    }

    printf(
        "Sparse Matrix: %d x %d, non-zero=%d\n",
        matrix->rows,
        matrix->cols,
        entryCount
    );

    for (int row = 0; row < matrix->rows; row++) {
        for (int col = 0; col < matrix->cols; col++) {
            int value = 0;

            if (hasCurrent && current.row == row && current.col == col) {
                value = current.value;
                entryIndex++;

                if (entryIndex < entryCount) {
                    STATUS status = getItemArrayList(
                        matrix->entries,
                        entryIndex,
                        &current
                    );
                    if (status != STATUS_SUCCESS) {
                        return status;
                    }
                }
                else {
                    hasCurrent = 0;
                }
            }

            printf("%5d", value);
        }
        printf("\n");
    }

    return printArrayList(matrix->entries);
}
