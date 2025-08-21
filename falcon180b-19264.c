//Falcon-180B DATASET v1.0 Category: Educational ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_VALUE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Stack;

void init_stack(Stack* stack) {
    stack->size = 0;
}

int is_stack_full(Stack* stack) {
    return stack->size == MAX_SIZE;
}

int is_stack_empty(Stack* stack) {
    return stack->size == 0;
}

void push(Stack* stack, int value) {
    if (is_stack_full(stack)) {
        printf("Stack is full!\n");
        return;
    }
    stack->data[stack->size] = value;
    stack->size++;
}

int pop(Stack* stack) {
    if (is_stack_empty(stack)) {
        printf("Stack is empty!\n");
        return -1;
    }
    int value = stack->data[stack->size - 1];
    stack->size--;
    return value;
}

int peek(Stack* stack) {
    if (is_stack_empty(stack)) {
        printf("Stack is empty!\n");
        return -1;
    }
    return stack->data[stack->size - 1];
}

void print_stack(Stack* stack) {
    if (is_stack_empty(stack)) {
        printf("Stack is empty!\n");
        return;
    }
    printf("Stack: ");
    for (int i = 0; i < stack->size; i++) {
        printf("%d ", stack->data[i]);
    }
    printf("\n");
}

int main() {
    Stack stack;
    init_stack(&stack);

    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        push(&stack, rand() % MAX_VALUE);
    }

    print_stack(&stack);

    while (!is_stack_empty(&stack)) {
        int value = pop(&stack);
        printf("Popped value: %d\n", value);
    }

    return 0;
}