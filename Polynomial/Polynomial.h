#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include "ArrayList.h"

typedef ArrayList Polynomial;
typedef PolynomialTerm elementType;

extern Polynomial* createPolynomial(int capacity);
extern STATUS destroyPolynomial(Polynomial* polynomial);
extern STATUS clearPolynomial(Polynomial* polynomial);
extern int termCountPolynomial(const Polynomial* polynomial);

extern STATUS addItemPolynomial(
    Polynomial* polynomial,
    elementType item
);
extern STATUS addPolynomial(
    const Polynomial* left,
    const Polynomial* right,
    Polynomial* result
);
extern STATUS printPolynomial(const Polynomial* polynomial);

#endif
