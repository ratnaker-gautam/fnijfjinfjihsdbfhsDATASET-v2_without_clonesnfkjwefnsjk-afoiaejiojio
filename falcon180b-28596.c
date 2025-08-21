//Falcon-180B DATASET v1.0 Category: Error handling ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Function to push an element onto the stack
void push(int *stack, int top, int element) {
    if (top >= MAX_SIZE - 1) {
        printf("Error: Stack overflow\n");
        exit(1);
    }
    stack[++top] = element;
}

// Function to pop an element from the stack
int pop(int *stack, int top) {
    if (top <= 0) {
        printf("Error: Stack underflow\n");
        exit(1);
    }
    return stack[top--];
}

// Function to display the contents of the stack
void display(int *stack, int top) {
    if (top <= 0) {
        printf("Error: Stack is empty\n");
        exit(1);
    }
    printf("Stack: ");
    for (int i = top; i >= 0; i--) {
        printf("%d ", stack[i]);
    }
    printf("\n");
}

int main() {
    int stack[MAX_SIZE];
    int top = -1;

    // Test push function
    push(stack, top, 10);
    push(stack, top, 20);
    push(stack, top, 30);
    display(stack, top);

    // Test pop function
    top = pop(stack, top);
    top = pop(stack, top);
    display(stack, top);

    // Test stack overflow error
    for (int i = 0; i < MAX_SIZE - 1; i++) {
        push(stack, top, i);
    }
    push(stack, top, 100);

    // Test stack underflow error
    for (int i = 0; i < MAX_SIZE - 1; i++) {
        pop(stack, top);
    }
    pop(stack, top);

    return 0;
}