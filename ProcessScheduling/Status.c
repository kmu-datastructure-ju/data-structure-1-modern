#include "Status.h"

const char* statusString(STATUS status) {
    switch (status) {
    case STATUS_SUCCESS:
        return "success";
    case STATUS_NULL_POINTER:
        return "null pointer";
    case STATUS_INVALID_ARGUMENT:
        return "invalid argument";
    case STATUS_INVALID_CAPACITY:
        return "invalid capacity";
    case STATUS_MEMORY_ALLOCATION:
        return "memory allocation failed";
    case STATUS_EMPTY:
        return "empty container";
    case STATUS_FULL:
        return "full container";
    case STATUS_OUT_OF_RANGE:
        return "out of range";
    case STATUS_DIMENSION_MISMATCH:
        return "dimension mismatch";
    case STATUS_ARITHMETIC_OVERFLOW:
        return "arithmetic overflow";
    default:
        return "unknown status";
    }
}
