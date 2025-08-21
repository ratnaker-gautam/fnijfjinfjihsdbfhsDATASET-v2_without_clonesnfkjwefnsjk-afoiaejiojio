//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#define MAX_SIZE 10

typedef struct Stack {
    int top;
    int data[MAX_SIZE];
} Stack;

void initialize(Stack *stack) {
    stack->top = -1;
}

int is_full(Stack *stack) {
    return stack->top == MAX_SIZE - 1;
}

int is_empty(Stack *stack) {
    return stack->top == -1;
}

void push(Stack *stack, int value) {
    if (is_full(stack)) {
        printf("Stack is full. Cannot push %d.\n", value);
        return;
    }

    stack->data[++stack->top] = value;
}

int pop(Stack *stack) {
    if (is_empty(stack)) {
        printf("Stack is empty. Cannot pop.\n");
        return -1;
    }

    return stack->data[stack->top--];
}

int main() {
    Stack myStack;
    initialize(&myStack);

    push(&myStack, 5);
    push(&myStack, 10);
    push(&myStack, 15);

    printf("Top element is %d.\n", myStack.data[myStack.top]);
    printf("Stack size is %d.\n", myStack.top + 1);

    printf("Popped %d.\n", pop(&myStack));
    printf("Popped %d.\n", pop(&myStack));

    push(&myStack, 20);

    printf("Top element is %d.\n", myStack.data[myStack.top]);
    printf("Stack size is %d.\n", myStack.top + 1);

    return 0;
}