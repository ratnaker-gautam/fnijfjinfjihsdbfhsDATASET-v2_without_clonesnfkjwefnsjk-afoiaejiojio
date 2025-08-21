//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int *arr;
    int size;
} Stack;

Stack *createStack(int size) {
    Stack *stack = (Stack *)malloc(sizeof(Stack));
    stack->arr = (int *)malloc(sizeof(int) * size);
    stack->size = size;
    return stack;
}

void push(Stack *stack, int data) {
    if (stack->size == 0) {
        printf("Stack is full!\n");
        return;
    }
    stack->arr[stack->size - 1] = data;
    stack->size--;
}

int pop(Stack *stack) {
    if (stack->size == MAX_SIZE) {
        printf("Stack is empty!\n");
        return -1;
    }
    int data = stack->arr[stack->size];
    stack->size++;
    return data;
}

int main() {
    int n;
    printf("Enter the number of disks: ");
    scanf("%d", &n);
    Stack *source = createStack(n);
    Stack *destination = createStack(n);
    Stack *auxiliary = createStack(n);
    for (int i = n; i >= 1; i--) {
        push(source, i);
    }
    printf("Initial state:\n");
    printf("Source: ");
    for (int i = n; i >= 1; i--) {
        printf("%d ", source->arr[i - 1]);
    }
    printf("\nDestination: ");
    printf("\nAuxiliary: ");
    toh(source, destination, auxiliary, n);
    printf("Final state:\n");
    printf("Source: ");
    for (int i = n; i >= 1; i--) {
        printf("%d ", source->arr[i - 1]);
    }
    printf("\nDestination: ");
    for (int i = n; i >= 1; i--) {
        printf("%d ", destination->arr[i - 1]);
    }
    printf("\nAuxiliary: ");
    return 0;
}

void toh(Stack *source, Stack *destination, Stack *auxiliary, int n) {
    if (n == 1) {
        push(destination, pop(source));
        return;
    }
    toh(source, auxiliary, destination, n - 1);
    push(destination, pop(source));
    toh(auxiliary, destination, source, n - 1);
}