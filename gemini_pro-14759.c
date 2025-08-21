//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define MAX_STACK_SIZE 100

typedef struct {
    int *items;
    int top;
} Stack;

Stack *create_stack(int size) {
    Stack *stack = (Stack *)malloc(sizeof(Stack));
    stack->items = (int *)malloc(sizeof(int) * size);
    stack->top = -1;
    return stack;
}

void push(Stack *stack, int item) {
    if (stack->top == MAX_STACK_SIZE - 1) {
        printf("Stack overflow!\n");
        return;
    }
    stack->items[++stack->top] = item;
}

int pop(Stack *stack) {
    if (stack->top == -1) {
        printf("Stack underflow!\n");
        return -1;
    }
    return stack->items[stack->top--];
}

int main() {
    int n;
    printf("Enter the number of disks: ");
    scanf("%d", &n);

    Stack *source = create_stack(n);
    Stack *destination = create_stack(n);
    Stack *auxiliary = create_stack(n);

    for (int i = n; i >= 1; i--) {
        push(source, i);
    }

    printf("Initial state:\n");
    printf("Source: ");
    for (int i = source->top; i >= 0; i--) {
        printf("%d ", source->items[i]);
    }
    printf("\n");
    printf("Destination: ");
    for (int i = destination->top; i >= 0; i--) {
        printf("%d ", destination->items[i]);
    }
    printf("\n");
    printf("Auxiliary: ");
    for (int i = auxiliary->top; i >= 0; i--) {
        printf("%d ", auxiliary->items[i]);
    }
    printf("\n\n");

    tower_of_hanoi(n, source, destination, auxiliary);

    printf("Final state:\n");
    printf("Source: ");
    for (int i = source->top; i >= 0; i--) {
        printf("%d ", source->items[i]);
    }
    printf("\n");
    printf("Destination: ");
    for (int i = destination->top; i >= 0; i--) {
        printf("%d ", destination->items[i]);
    }
    printf("\n");
    printf("Auxiliary: ");
    for (int i = auxiliary->top; i >= 0; i--) {
        printf("%d ", auxiliary->items[i]);
    }
    printf("\n");

    return 0;
}

void tower_of_hanoi(int n, Stack *source, Stack *destination, Stack *auxiliary) {
    if (n == 1) {
        push(destination, pop(source));
        return;
    }

    tower_of_hanoi(n - 1, source, auxiliary, destination);
    push(destination, pop(source));
    tower_of_hanoi(n - 1, auxiliary, destination, source);
}