#include "MyInteger.h"

#include <limits.h>
#include <stddef.h>

STATUS add(
    my_integer left,
    my_integer right,
    my_integer* outResult
) {
    if (outResult == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (left > UINT_MAX - right) {
        return STATUS_OVERFLOW;
    }

    *outResult = left + right;
    return STATUS_SUCCESS;
}

STATUS minus(
    my_integer left,
    my_integer right,
    my_integer* outResult
) {
    if (outResult == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (left < right) {
        return STATUS_UNDERFLOW;
    }

    *outResult = left - right;
    return STATUS_SUCCESS;
}

STATUS mult(
    my_integer left,
    my_integer right,
    my_integer* outResult
) {
    if (outResult == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (right != 0U && left > UINT_MAX / right) {
        return STATUS_OVERFLOW;
    }

    *outResult = left * right;
    return STATUS_SUCCESS;
}

STATUS divid(
    my_integer left,
    my_integer right,
    my_integer* outResult
) {
    if (outResult == NULL) {
        return STATUS_NULL_POINTER;
    }

    if (right == 0U) {
        return STATUS_DIVISION_BY_ZERO;
    }

    if (left % right != 0U) {
        return STATUS_NOT_DIVISIBLE;
    }

    *outResult = left / right;
    return STATUS_SUCCESS;
}
