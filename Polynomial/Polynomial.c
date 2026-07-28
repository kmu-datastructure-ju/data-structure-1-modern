#include "Polynomial.h"

#include <limits.h>
#include <stdio.h>

static int addWouldOverflow(int left, int right) {
    return (right > 0 && left > INT_MAX - right) ||
        (right < 0 && left < INT_MIN - right);
}

Polynomial* createPolynomial(int capacity) {
    return createArrayList(capacity);
}

STATUS destroyPolynomial(Polynomial* polynomial) {
    return destroyArrayList(polynomial);
}

STATUS clearPolynomial(Polynomial* polynomial) {
    return clearArrayList(polynomial);
}

int termCountPolynomial(const Polynomial* polynomial) {
    return sizeArrayList(polynomial);
}

STATUS addItemPolynomial(
    Polynomial* polynomial,
    elementType item
) {
    int size;
    int position = 0;

    if (polynomial == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (item.expo < 0) {
        return STATUS_INVALID_ARGUMENT;
    }

    size = sizeArrayList(polynomial);

    while (position < size) {
        elementType current;
        STATUS status = getItemArrayList(polynomial, position, &current);

        if (status != STATUS_SUCCESS) {
            return status;
        }

        if (current.expo <= item.expo) {
            break;
        }
        position++;
    }

    if (position < size) {
        elementType current;
        STATUS status = getItemArrayList(polynomial, position, &current);

        if (status != STATUS_SUCCESS) {
            return status;
        }

        if (current.expo == item.expo) {
            elementType removed;

            if (addWouldOverflow(current.coef, item.coef)) {
                return STATUS_ARITHMETIC_OVERFLOW;
            }

            current.coef += item.coef;
            if (current.coef == 0) {
                return deleteArrayList(polynomial, position, &removed);
            }

            return replaceItemArrayList(polynomial, position, current);
        }
    }

    if (item.coef == 0) {
        return STATUS_SUCCESS;
    }

    return insertArrayList(polynomial, position, item);
}

STATUS addPolynomial(
    const Polynomial* left,
    const Polynomial* right,
    Polynomial* result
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

    leftSize = sizeArrayList(left);
    rightSize = sizeArrayList(right);

    if (capacityArrayList(result) < leftSize + rightSize) {
        return STATUS_FULL;
    }

    /* Validate all same-exponent additions before modifying result. */
    while (i < leftSize && j < rightSize) {
        elementType leftTerm;
        elementType rightTerm;

        status = getItemArrayList(left, i, &leftTerm);
        if (status != STATUS_SUCCESS) {
            return status;
        }

        status = getItemArrayList(right, j, &rightTerm);
        if (status != STATUS_SUCCESS) {
            return status;
        }

        if (leftTerm.expo == rightTerm.expo) {
            if (addWouldOverflow(leftTerm.coef, rightTerm.coef)) {
                return STATUS_ARITHMETIC_OVERFLOW;
            }
            i++;
            j++;
        }
        else if (leftTerm.expo > rightTerm.expo) {
            i++;
        }
        else {
            j++;
        }
    }

    status = clearPolynomial(result);
    if (status != STATUS_SUCCESS) {
        return status;
    }

    i = 0;
    j = 0;

    while (i < leftSize || j < rightSize) {
        elementType term;

        if (i >= leftSize) {
            status = getItemArrayList(right, j++, &term);
        }
        else if (j >= rightSize) {
            status = getItemArrayList(left, i++, &term);
        }
        else {
            elementType leftTerm;
            elementType rightTerm;

            status = getItemArrayList(left, i, &leftTerm);
            if (status != STATUS_SUCCESS) {
                return status;
            }

            status = getItemArrayList(right, j, &rightTerm);
            if (status != STATUS_SUCCESS) {
                return status;
            }

            if (leftTerm.expo > rightTerm.expo) {
                term = leftTerm;
                i++;
            }
            else if (leftTerm.expo < rightTerm.expo) {
                term = rightTerm;
                j++;
            }
            else {
                term.coef = leftTerm.coef + rightTerm.coef;
                term.expo = leftTerm.expo;
                i++;
                j++;
            }
        }

        if (status != STATUS_SUCCESS) {
            return status;
        }

        if (term.coef != 0) {
            status = insertArrayList(
                result,
                sizeArrayList(result),
                term
            );
            if (status != STATUS_SUCCESS) {
                return status;
            }
        }
    }

    return STATUS_SUCCESS;
}

STATUS printPolynomial(const Polynomial* polynomial) {
    int size;

    if (polynomial == NULL) {
        return STATUS_NULL_POINTER;
    }

    size = sizeArrayList(polynomial);
    printf("Polynomial: ");

    if (size == 0) {
        printf("0\n");
        return STATUS_SUCCESS;
    }

    for (int i = 0; i < size; i++) {
        elementType term;
        long long absoluteCoefficient;
        STATUS status = getItemArrayList(polynomial, i, &term);

        if (status != STATUS_SUCCESS) {
            return status;
        }

        if (i > 0) {
            printf(term.coef < 0 ? " - " : " + ");
        }
        else if (term.coef < 0) {
            printf("-");
        }

        absoluteCoefficient = term.coef < 0
            ? -(long long)term.coef
            : (long long)term.coef;

        if (term.expo == 0) {
            printf("%lld", absoluteCoefficient);
        }
        else {
            if (absoluteCoefficient != 1) {
                printf("%lld", absoluteCoefficient);
            }
            printf("x");
            if (term.expo != 1) {
                printf("^%d", term.expo);
            }
        }
    }

    printf("\n");
    return STATUS_SUCCESS;
}
