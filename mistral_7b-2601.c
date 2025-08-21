//MISTRAL-7B DATASET v1.0 Category: Recursive ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int top;
} Stack;

void initializeStack(Stack *stack) {
    stack->top = -1;
}

void push(Stack *stack, int value) {
    stack->data[++stack->top] = value;
}

int pop(Stack *stack) {
    return stack->data[stack->top--];
}

int maxRecursive(int arr[], int low, int high, Stack *stack) {
    if (low > high) {
        push(stack, arr[low]);
        return arr[low];
    }

    int mid = (low + high) / 2;
    int leftMax = maxRecursive(arr, low, mid, stack);
    int rightMax = maxRecursive(arr, mid + 1, high, stack);

    if (leftMax > rightMax) {
        push(stack, leftMax);
    } else {
        push(stack, rightMax);
    }

    return topElement(stack);
}

int topElement(Stack *stack) {
    return stack->data[stack->top];
}

int main() {
    int arr[SIZE] = {3, 5, 8, 1, 6, 9, 2, 7, 4};
    Stack stack;
    initializeStack(&stack);

    maxRecursive(arr, 0, SIZE - 1, &stack);

    printf("The maximum element in the array is %d\n", topElement(&stack));

    return 0;
}