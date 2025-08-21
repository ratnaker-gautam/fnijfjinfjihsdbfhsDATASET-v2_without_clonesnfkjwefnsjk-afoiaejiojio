//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char data[MAX_SIZE];
    int top;
} Stack;

void push(Stack *stack, char element) {
    if (stack->top == MAX_SIZE - 1) {
        printf("Stack Overflow\n");
        return;
    }
    stack->data[++stack->top] = element;
}

char pop(Stack *stack) {
    if (stack->top == -1) {
        printf("Stack Underflow\n");
        return '\0';
    }
    return stack->data[stack->top--];
}

void display(Stack stack) {
    if (stack.top == -1)
        printf("Stack is empty\n");
    else {
        printf("Elements in the stack are: ");
        for (int i = stack.top; i >= 0; i--)
            printf("%c ", stack.data[i]);
        printf("\n");
    }
}

int main() {
    Stack stack;
    stack.top = -1;

    push(&stack, 'A');
    push(&stack, 'B');
    push(&stack, 'C');

    display(stack);

    char popped_element = pop(&stack);
    printf("Popped element is: %c\n", popped_element);

    display(stack);

    return 0;
}