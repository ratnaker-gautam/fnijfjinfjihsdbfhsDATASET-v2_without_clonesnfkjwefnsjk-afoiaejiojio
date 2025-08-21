//Falcon-180B DATASET v1.0 Category: Error handling ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_STACK_SIZE 100

// Stack structure definition
typedef struct {
    int top;
    int stack[MAX_STACK_SIZE];
} Stack;

// Stack initialization function
void init_stack(Stack* s) {
    s->top = -1;
}

// Push function to add an element to the stack
void push(Stack* s, int value) {
    if (s->top >= MAX_STACK_SIZE - 1) {
        printf("Stack overflow error!\n");
        exit(1);
    }
    s->top++;
    s->stack[s->top] = value;
}

// Pop function to remove and return the top element from the stack
int pop(Stack* s) {
    if (s->top < 0) {
        printf("Stack underflow error!\n");
        exit(1);
    }
    int value = s->stack[s->top];
    s->top--;
    return value;
}

// Peek function to return the top element without removing it
int peek(Stack* s) {
    if (s->top < 0) {
        printf("Stack is empty!\n");
        exit(1);
    }
    return s->stack[s->top];
}

// Display function to print the current state of the stack
void display_stack(Stack* s) {
    if (s->top < 0) {
        printf("Stack is empty!\n");
    } else {
        printf("Current stack: ");
        for (int i = s->top; i >= 0; i--) {
            printf("%d ", s->stack[i]);
        }
        printf("\n");
    }
}

int main() {
    Stack stack;
    init_stack(&stack);

    push(&stack, 10);
    push(&stack, 20);
    push(&stack, 30);

    display_stack(&stack);

    int value = pop(&stack);
    printf("Popped value: %d\n", value);

    display_stack(&stack);

    value = peek(&stack);
    printf("Top value: %d\n", value);

    return 0;
}