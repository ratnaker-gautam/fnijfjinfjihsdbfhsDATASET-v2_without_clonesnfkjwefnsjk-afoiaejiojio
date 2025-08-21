//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct {
    int data[MAX_SIZE];
    int top;
} Stack;

void init_stack(Stack *stack) {
    stack->top = -1;
}

int is_full(Stack *stack) {
    return stack->top == MAX_SIZE - 1;
}

void push(Stack *stack, int value) {
    if (!is_full(stack)) {
        stack->data[++stack->top] = value;
    } else {
        printf("Error: Stack Overflow\n");
        exit(1);
    }
}

int pop(Stack *stack) {
    if (!is_empty(stack)) {
        return stack->data[stack->top--];
    } else {
        printf("Error: Stack Underflow\n");
        exit(1);
    }
}

int is_empty(Stack *stack) {
    return stack->top == -1;
}

int main() {
    Stack calculator;
    int a = 5, b = 10, c, d, result;

    init_stack(&calculator);

    push(&calculator, a);
    push(&calculator, b);

    c = pop(&calculator);
    d = pop(&calculator);

    result = c + d;

    printf("The sum of %d and %d is %d\n", d, c, result);

    push(&calculator, result);

    c = pop(&calculator);
    b = 3;

    result = c * b;

    printf("The product of %d and %d is %d\n", c, b, result);

    push(&calculator, result);

    a = 2;

    c = pop(&calculator);
    d = pop(&calculator);

    result = c - d;

    printf("The difference of %d and %d is %d\n", d, c, result);

    push(&calculator, result);

    d = pop(&calculator);
    c = pop(&calculator);

    result = c / d;

    printf("The quotient of %d and %d is %d\n", d, c, result);

    push(&calculator, result);

    d = pop(&calculator);
    c = pop(&calculator);

    result = c % d;

    printf("The remainder of %d divided by %d is %d\n", d, c, result);

    push(&calculator, result);

    return 0;
}