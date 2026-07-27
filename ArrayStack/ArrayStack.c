#include <stdio.h>
#include <stdlib.h>

#include "ArrayStack.h"

arrayStackResult createArrayStack(int capacity) {
    arrayStackResult result = { ERROR_NONE, NULL };
    ArrayStack* s;

    if (capacity <= 0) {
        result.error = ERROR_INVALID_CAPACITY;
        return result;
    }

    s = malloc(sizeof(*s));
    if (s == NULL) {
        result.error = ERROR_MEMORY_ALLOCATION;
        return result;
    }

    s->data = malloc(sizeof(*s->data) * (size_t)capacity);
    if (s->data == NULL) {
        free(s);
        result.error = ERROR_MEMORY_ALLOCATION;
        return result;
    }

    s->top = -1;
    s->capacity = capacity;

    result.value = s;
    return result;
}

ERROR destroyArrayStack(ArrayStack* s) {
    if (s == NULL) {
        return ERROR_NULL_POINTER;
    }

    free(s->data);
    free(s);

    return ERROR_NONE;
}

arrayStackIntResult emptyArrayStack(const ArrayStack* s) {
    arrayStackIntResult result = { ERROR_NONE, 0 };

    if (s == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    result.value = (s->top == -1);
    return result;
}

arrayStackIntResult fullArrayStack(const ArrayStack* s) {
    arrayStackIntResult result = { ERROR_NONE, 0 };

    if (s == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    result.value = (s->top == s->capacity - 1);
    return result;
}

arrayStackIntResult sizeArrayStack(const ArrayStack* s) {
    arrayStackIntResult result = { ERROR_NONE, 0 };

    if (s == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    result.value = s->top + 1;
    return result;
}

arrayStackIntResult capacityArrayStack(const ArrayStack* s) {
    arrayStackIntResult result = { ERROR_NONE, 0 };

    if (s == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    result.value = s->capacity;
    return result;
}

ERROR pushArrayStack(ArrayStack* s, stackElement item) {
    if (s == NULL) {
        return ERROR_NULL_POINTER;
    }

    if (s->top == s->capacity - 1) {
        return ERROR_FULL;
    }

    s->top++;
    s->data[s->top] = item;

    return ERROR_NONE;
}

stackElementResult popArrayStack(ArrayStack* s) {
    stackElementResult result = { ERROR_NONE, 0 };

    if (s == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    if (s->top == -1) {
        result.error = ERROR_EMPTY;
        return result;
    }

    result.value = s->data[s->top];
    s->top--;

    return result;
}

stackElementResult peekArrayStack(const ArrayStack* s) {
    stackElementResult result = { ERROR_NONE, 0 };

    if (s == NULL) {
        result.error = ERROR_NULL_POINTER;
        return result;
    }

    if (s->top == -1) {
        result.error = ERROR_EMPTY;
        return result;
    }

    result.value = s->data[s->top];
    return result;
}

ERROR initArrayStack(ArrayStack* s) {
    if (s == NULL) {
        return ERROR_NULL_POINTER;
    }

    s->top = -1;
    return ERROR_NONE;
}

ERROR printArrayStack(const ArrayStack* s) {
    if (s == NULL) {
        return ERROR_NULL_POINTER;
    }

    printf("Array Stack:\n");
    printf("Size: %d, Capacity: %d, Top: %d\n",
        s->top + 1, s->capacity, s->top);
    printf("Data: ");

    for (int i = 0; i <= s->top; i++) {
        printf("%d", s->data[i]);

        if (i < s->top) {
            printf(", ");
        }
    }

    printf("\n");
    return ERROR_NONE;
}