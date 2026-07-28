#ifndef ARRAY_LIST_H
#define ARRAY_LIST_H

#include "Status.h"

typedef struct polynomialTermType {
    int coef;
    int expo;
} PolynomialTerm;

typedef PolynomialTerm elementArrayList;

typedef struct arrayListType {
    elementArrayList* data;
    int size;
    int capacity;
} ArrayList;

extern ArrayList* createArrayList(int capacity);
extern STATUS destroyArrayList(ArrayList* list);

extern int isEmptyArrayList(const ArrayList* list);
extern int isFullArrayList(const ArrayList* list);
extern int sizeArrayList(const ArrayList* list);
extern int capacityArrayList(const ArrayList* list);

extern STATUS insertArrayList(
    ArrayList* list,
    int position,
    elementArrayList item
);
extern STATUS deleteArrayList(
    ArrayList* list,
    int position,
    elementArrayList* outItem
);
extern STATUS getItemArrayList(
    const ArrayList* list,
    int position,
    elementArrayList* outItem
);
extern STATUS replaceItemArrayList(
    ArrayList* list,
    int position,
    elementArrayList item
);
extern STATUS clearArrayList(ArrayList* list);
extern STATUS printArrayList(const ArrayList* list);

#endif
