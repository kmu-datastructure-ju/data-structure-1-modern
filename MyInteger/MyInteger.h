#ifndef MY_INTEGER_H
#define MY_INTEGER_H

typedef unsigned int my_integer;

typedef enum myIntegerStatusType {
    STATUS_SUCCESS = 0,
    STATUS_NULL_POINTER,
    STATUS_OVERFLOW,
    STATUS_UNDERFLOW,
    STATUS_DIVISION_BY_ZERO,
    STATUS_NOT_DIVISIBLE
} STATUS;

extern STATUS add(
    my_integer left,
    my_integer right,
    my_integer* outResult
);
extern STATUS minus(
    my_integer left,
    my_integer right,
    my_integer* outResult
);
extern STATUS mult(
    my_integer left,
    my_integer right,
    my_integer* outResult
);
extern STATUS divid(
    my_integer left,
    my_integer right,
    my_integer* outResult
);

#endif
