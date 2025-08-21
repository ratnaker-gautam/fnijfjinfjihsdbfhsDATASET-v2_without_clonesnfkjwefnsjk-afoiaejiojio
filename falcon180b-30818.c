//Falcon-180B DATASET v1.0 Category: Recursive ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>

#define MAX_STACK_SIZE 100

// Structure for stack
typedef struct {
    int top;
    int stack[MAX_STACK_SIZE];
} Stack;

// Function to initialize the stack
void init(Stack* stack) {
    stack->top = -1;
}

// Function to push an element onto the stack
void push(Stack* stack, int element) {
    if (stack->top == MAX_STACK_SIZE - 1) {
        printf("Stack overflow. Cannot push element.\n");
        return;
    }
    stack->top++;
    stack->stack[stack->top] = element;
}

// Function to pop an element from the stack
int pop(Stack* stack) {
    if (stack->top == -1) {
        printf("Stack underflow. Cannot pop element.\n");
        return -1;
    }
    int element = stack->stack[stack->top];
    stack->top--;
    return element;
}

// Function to print the elements of the stack
void printStack(Stack* stack) {
    if (stack->top == -1) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack elements:\n");
    for (int i = 0; i <= stack->top; i++) {
        printf("%d ", stack->stack[i]);
    }
    printf("\n");
}

// Function to reverse the elements of the stack
void reverseStack(Stack* stack) {
    int temp[MAX_STACK_SIZE];
    int index = 0;
    while (stack->top >= 0) {
        temp[index++] = pop(stack);
    }
    stack->top = -1;
    while (index > 0) {
        push(stack, temp[--index]);
    }
}

// Function to check if the stack is empty
int isEmpty(Stack* stack) {
    return stack->top == -1;
}

int main() {
    Stack stack;
    init(&stack);
    push(&stack, 10);
    push(&stack, 20);
    push(&stack, 30);
    push(&stack, 40);
    push(&stack, 50);
    printStack(&stack);
    reverseStack(&stack);
    printStack(&stack);
    while (!isEmpty(&stack)) {
        int element = pop(&stack);
        printf("%d popped from stack.\n", element);
    }
    return 0;
}