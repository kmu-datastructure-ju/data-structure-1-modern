#ifndef ARRAY_STACK_H
#define ARRAY_STACK_H

typedef int stackElement;

typedef enum statusType {
    STATUS_SUCCESS = 0,
    STATUS_NULL_POINTER,
    STATUS_EMPTY,
    STATUS_FULL
} STATUS;

typedef struct arrayStackType {
    stackElement* data;
    int top;
    int capacity;
} ArrayStack;

extern ArrayStack* createArrayStack(int capacity);
extern STATUS destroyArrayStack(ArrayStack* stack);

extern int emptyArrayStack(const ArrayStack* stack);
extern int fullArrayStack(const ArrayStack* stack);
extern int sizeArrayStack(const ArrayStack* stack);
extern int capacityArrayStack(const ArrayStack* stack);

extern STATUS pushArrayStack(ArrayStack* stack, stackElement item);
extern STATUS popArrayStack(ArrayStack* stack, stackElement* outItem);
extern STATUS peekArrayStack(const ArrayStack* stack, stackElement* outItem);
extern STATUS clearArrayStack(ArrayStack* stack);
extern STATUS printArrayStack(const ArrayStack* stack);

#endif
