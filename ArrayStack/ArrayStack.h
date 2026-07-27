#pragma once
#ifndef ARRAY_STACK_H
#define ARRAY_STACK_H

typedef int stackElement;

typedef enum errorType {
    ERROR_NONE = 0,
    ERROR_NULL_POINTER,
    ERROR_INVALID_CAPACITY,
    ERROR_MEMORY_ALLOCATION,
    ERROR_EMPTY,
    ERROR_FULL
} ERROR;

typedef struct arrayStackType {
    stackElement* data;
    int top;
    int capacity;
} ArrayStack;

typedef struct arrayStackResultType {
    ERROR error;
    ArrayStack* value;
} arrayStackResult;

typedef struct arrayStackIntResultType {
    ERROR error;
    int value;
} arrayStackIntResult;

typedef struct stackElementResultType {
    ERROR error;
    stackElement value;
} stackElementResult;

extern arrayStackResult createArrayStack(int capacity);
extern ERROR destroyArrayStack(ArrayStack* s);

extern arrayStackIntResult emptyArrayStack(const ArrayStack* s);
extern arrayStackIntResult fullArrayStack(const ArrayStack* s);
extern arrayStackIntResult sizeArrayStack(const ArrayStack* s);
extern arrayStackIntResult capacityArrayStack(const ArrayStack* s);

extern ERROR pushArrayStack(ArrayStack* s, stackElement item);
extern stackElementResult popArrayStack(ArrayStack* s);
extern stackElementResult peekArrayStack(const ArrayStack* s);
extern ERROR initArrayStack(ArrayStack* s);
extern ERROR printArrayStack(const ArrayStack* s);

#endif