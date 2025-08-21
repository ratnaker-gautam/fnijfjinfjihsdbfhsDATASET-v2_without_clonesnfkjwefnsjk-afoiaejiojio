//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Define the maximum size of the stack
#define MAX_SIZE 100

// Define the stack structure
typedef struct {
    int data[MAX_SIZE]; // The stack data
    int top; // The top of the stack
} Stack;

// Initialize the stack
void initStack(Stack *stack) {
    stack->top = -1;
}

// Check if the stack is empty
int isStackEmpty(Stack *stack) {
    return (stack->top == -1);
}

// Check if the stack is full
int isStackFull(Stack *stack) {
    return (stack->top == MAX_SIZE - 1);
}

// Push an element onto the stack
void push(Stack *stack, int value) {
    if (isStackFull(stack)) {
        printf("Error: Stack is full\n");
        return;
    }
    stack->top++;
    stack->data[stack->top] = value;
}

// Pop an element from the stack
int pop(Stack *stack) {
    if (isStackEmpty(stack)) {
        printf("Error: Stack is empty\n");
        return -1;
    }
    int value = stack->data[stack->top];
    stack->top--;
    return value;
}

// Display the contents of the stack
void displayStack(Stack *stack) {
    if (isStackEmpty(stack)) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack contents:\n");
    for (int i = stack->top; i >= 0; i--) {
        printf("%d\n", stack->data[i]);
    }
}

// Main function
int main() {
    Stack stack;
    initStack(&stack);
    push(&stack, 10);
    push(&stack, 20);
    push(&stack, 30);
    push(&stack, 40);
    push(&stack, 50);
    displayStack(&stack);
    pop(&stack);
    pop(&stack);
    displayStack(&stack);
    return 0;
}