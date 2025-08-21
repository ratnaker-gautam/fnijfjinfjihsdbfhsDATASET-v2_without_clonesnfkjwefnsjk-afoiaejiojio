//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 1000
#define MIN_SIZE 1

typedef struct {
    int data[MAX_SIZE];
    int top;
} Stack;

void initialize(Stack *stack) {
    stack->top = -1;
}

int isFull(Stack *stack) {
    return stack->top == MAX_SIZE - 1;
}

int isEmpty(Stack *stack) {
    return stack->top == -1;
}

void push(Stack *stack, int value) {
    if (isFull(stack)) {
        fprintf(stderr, "Stack Overflow! Cannot push %d to stack.\n", value);
        exit(EXIT_FAILURE);
    }
    stack->data[++stack->top] = value;
}

int pop(Stack *stack) {
    if (isEmpty(stack)) {
        fprintf(stderr, "Stack Underflow! No value to pop from stack.\n");
        exit(EXIT_FAILURE);
    }
    return stack->data[stack->top--];
}

int main() {
    Stack intStack;
    initialize(&intStack);

    srand(time(NULL));

    printf("Generating random integers and pushing them to the stack.\n");
    for (int i = 0; i < 10; ++i) {
        int randomNumber = rand() % 100 + 1;
        printf("Pushing %d to stack...\n", randomNumber);
        push(&intStack, randomNumber);
    }

    printf("\nPopping integers from the stack one by one.\n");
    for (int i = 0; i < 10; ++i) {
        int poppedNumber = pop(&intStack);
        printf("Popped %d from stack.\n", poppedNumber);
    }

    if (isEmpty(&intStack)) {
        printf("Stack is empty.\n");
    } else {
        fprintf(stderr, "Stack is not empty! There is a %d left in the stack.\n", pop(&intStack));
    }

    return EXIT_SUCCESS;
}