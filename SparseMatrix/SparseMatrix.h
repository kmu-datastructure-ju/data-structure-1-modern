#ifndef SPARSE_MATRIX_H
#define SPARSE_MATRIX_H

#include "ArrayList.h"

typedef struct sparseMatrixType {
    int rows;
    int cols;
    ArrayList* entries;
} SparseMatrix;

typedef SparseMatrix sparseMatrix;

extern SparseMatrix* createSparseMatrix(int rows, int cols);
extern STATUS destroySparseMatrix(SparseMatrix* matrix);
extern STATUS clearSparseMatrix(SparseMatrix* matrix);

extern int rowCountSparseMatrix(const SparseMatrix* matrix);
extern int columnCountSparseMatrix(const SparseMatrix* matrix);
extern int nonZeroCountSparseMatrix(const SparseMatrix* matrix);

extern STATUS setElementSparseMatrix(
    SparseMatrix* matrix,
    int row,
    int col,
    int value
);
extern STATUS addElementSparseMatrix(
    SparseMatrix* matrix,
    int row,
    int col,
    int value
);
extern STATUS getElementSparseMatrix(
    const SparseMatrix* matrix,
    int row,
    int col,
    int* outValue
);
extern STATUS addSparseMatrix(
    const SparseMatrix* left,
    const SparseMatrix* right,
    SparseMatrix* result
);
extern STATUS printSparseMatrix(const SparseMatrix* matrix);

#endif
