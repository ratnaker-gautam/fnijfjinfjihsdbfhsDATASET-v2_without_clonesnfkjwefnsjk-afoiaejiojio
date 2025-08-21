//Falcon-180B DATASET v1.0 Category: Error handling ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

void push(int *stack, int *top, int value) {
    if (*top >= MAX_SIZE - 1) {
        printf("Stack Overflow Error\n");
        exit(1);
    }
    else {
        (*top)++;
        stack[*top] = value;
    }
}

int pop(int *stack, int *top) {
    if (*top <= 0) {
        printf("Stack Underflow Error\n");
        exit(1);
    }
    else {
        int value = stack[*top];
        (*top)--;
        return value;
    }
}

int peek(int *stack, int *top) {
    if (*top <= 0) {
        printf("Stack Underflow Error\n");
        exit(1);
    }
    else {
        return stack[*top];
    }
}

int isEmpty(int *stack, int *top) {
    return (*top <= 0);
}

int isFull(int *stack, int *top) {
    return (*top >= MAX_SIZE - 1);
}

int main() {
    int stack[MAX_SIZE];
    int top = -1;

    push(stack, &top, 10);
    push(stack, &top, 20);
    push(stack, &top, 30);

    printf("Top element is: %d\n", peek(stack, &top));

    pop(stack, &top);
    pop(stack, &top);

    printf("Top element is: %d\n", peek(stack, &top));

    return 0;
}