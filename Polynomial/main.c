#include <stdio.h>
#include <stdlib.h>

#include "Polynomial.h"
#include "Status.h"

static int requireStatus(const char* operation, STATUS status) {
    if (status == STATUS_SUCCESS) {
        return 1;
    }

    fprintf(stderr, "%s failed: %s\n", operation, statusString(status));
    return 0;
}

int main(void) {
    Polynomial* first = createPolynomial(10);
    Polynomial* second = createPolynomial(10);
    Polynomial* sum = createPolynomial(20);

    if (first == NULL || second == NULL || sum == NULL) {
        fprintf(stderr, "Failed to create polynomial objects.\n");
        if (first != NULL) {
            destroyPolynomial(first);
        }
        if (second != NULL) {
            destroyPolynomial(second);
        }
        if (sum != NULL) {
            destroyPolynomial(sum);
        }
        return EXIT_FAILURE;
    }

    if (!requireStatus("add first term", addItemPolynomial(first, (elementType){4, 0})) ||
        !requireStatus("add first term", addItemPolynomial(first, (elementType){2, 1})) ||
        !requireStatus("add first term", addItemPolynomial(first, (elementType){3, 2})) ||
        !requireStatus("add second term", addItemPolynomial(second, (elementType){4, 3})) ||
        !requireStatus("add second term", addItemPolynomial(second, (elementType){5, 0})) ||
        !requireStatus("print first", printPolynomial(first)) ||
        !requireStatus("print second", printPolynomial(second)) ||
        !requireStatus("add polynomials", addPolynomial(first, second, sum)) ||
        !requireStatus("print sum", printPolynomial(sum))) {
        destroyPolynomial(first);
        destroyPolynomial(second);
        destroyPolynomial(sum);
        return EXIT_FAILURE;
    }

    if (!requireStatus("destroy first", destroyPolynomial(first)) ||
        !requireStatus("destroy second", destroyPolynomial(second)) ||
        !requireStatus("destroy sum", destroyPolynomial(sum))) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
