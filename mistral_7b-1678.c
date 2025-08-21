//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 100
#define MIN_NUM -1000
#define MAX_NUM 1000

typedef struct {
    int num[MAX_SIZE];
    int top;
} Stack;

void initializeStack(Stack *stack) {
    stack->top = -1;
}

int isFull(Stack *stack) {
    return stack->top == MAX_SIZE - 1;
}

int isEmpty(Stack *stack) {
    return stack->top == -1;
}

void push(Stack *stack, int num) {
    if (!isFull(stack)) {
        stack->num[++stack->top] = num;
    } else {
        printf("Stack overflow! \n");
        exit(EXIT_FAILURE);
    }
}

int pop(Stack *stack) {
    if (!isEmpty(stack)) {
        return stack->num[stack->top--];
    } else {
        printf("Stack underflow! \n");
        exit(EXIT_FAILURE);
    }
}

void printStack(Stack stack) {
    printf("Stack contents: ");
    for (int i = stack.top; i >= 0; i--) {
        printf("%d ", stack.num[i]);
    }
    printf("\n");
}

void generateRandomNumbers(Stack *stack) {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int num = rand() % (MAX_NUM - MIN_NUM + 1) + MIN_NUM;
        push(stack, num);
    }
}

void calculateSumAndDifference(Stack stack) {
    int sum = 0;
    int diff = 0;

    for (int i = stack.top; i >= 0; i--) {
        sum += stack.num[i];
        diff += stack.num[i] * 2;
    }

    printf("Sum: %d \n", sum);
    printf("Difference: %d \n", diff);
}

int main() {
    Stack stack;
    initializeStack(&stack);

    printf("Initial stack: \n");
    printStack(stack);

    generateRandomNumbers(&stack);

    printf("\nRandomly generated numbers: \n");
    printStack(stack);

    calculateSumAndDifference(stack);

    return EXIT_SUCCESS;
}