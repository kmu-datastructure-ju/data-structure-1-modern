#include "MyInteger.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static void printResult(const char* operation, STATUS status, my_integer value) {
    if (status == STATUS_SUCCESS) {
        printf("%s = %u\n", operation, value);
        return;
    }

    printf("%s failed with status %d\n", operation, status);
}

int main(void) {
    my_integer result = 0;
    STATUS status;

    status = add(10U, 20U, &result);
    printResult("10 + 20", status, result);

    status = minus(20U, 5U, &result);
    printResult("20 - 5", status, result);

    status = mult(6U, 7U, &result);
    printResult("6 * 7", status, result);

    status = divid(20U, 5U, &result);
    printResult("20 / 5", status, result);

    status = divid(10U, 3U, &result);
    printResult("10 / 3", status, result);

    status = divid(10U, 0U, &result);
    printResult("10 / 0", status, result);

    status = minus(3U, 10U, &result);
    printResult("3 - 10", status, result);

    status = add(UINT_MAX, 1U, &result);
    printResult("UINT_MAX + 1", status, result);

    return EXIT_SUCCESS;
}
