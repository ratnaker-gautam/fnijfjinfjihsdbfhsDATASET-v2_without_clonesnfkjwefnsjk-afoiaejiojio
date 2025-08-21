//Falcon-180B DATASET v1.0 Category: Error handling ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

// Function prototypes
void push(int* stack, int* top, int value);
int pop(int* stack, int* top);
int peek(int* stack, int* top);
bool isEmpty(int* stack, int* top);
bool isFull(int* stack, int* top);

int main() {
    int stack[MAX_SIZE];
    int top = -1;

    push(&stack, &top, 10);
    push(&stack, &top, 20);
    push(&stack, &top, 30);
    push(&stack, &top, 40);

    printf("Stack size: %d\n", top + 1);

    printf("Top element: %d\n", peek(&stack, &top));

    pop(&stack, &top);
    pop(&stack, &top);

    printf("Stack size: %d\n", top + 1);

    printf("Top element: %d\n", peek(&stack, &top));

    return 0;
}

// Function definitions
void push(int* stack, int* top, int value) {
    if (isFull(stack, top)) {
        printf("Error: Stack overflow\n");
        exit(1);
    }

    *(stack + ++(*top)) = value;
}

int pop(int* stack, int* top) {
    if (isEmpty(stack, top)) {
        printf("Error: Stack underflow\n");
        exit(1);
    }

    int value = *(stack + (*top)--);
    return value;
}

int peek(int* stack, int* top) {
    if (isEmpty(stack, top)) {
        printf("Error: Empty stack\n");
        exit(1);
    }

    return *(stack + (*top));
}

bool isEmpty(int* stack, int* top) {
    return (*top == -1);
}

bool isFull(int* stack, int* top) {
    return (*top == MAX_SIZE - 1);
}