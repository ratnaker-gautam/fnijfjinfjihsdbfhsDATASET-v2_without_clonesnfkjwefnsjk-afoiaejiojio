//Falcon-180B DATASET v1.0 Category: Educational ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char data[MAX_SIZE];
    int top;
} Stack;

void push(Stack* stack, char element) {
    if (stack->top == MAX_SIZE - 1) {
        printf("Stack is full. Cannot push %c.\n", element);
        return;
    }
    stack->data[++stack->top] = element;
}

char pop(Stack* stack) {
    if (stack->top == -1) {
        printf("Stack is empty. Cannot pop.\n");
        return '\0';
    }
    return stack->data[stack->top--];
}

void display(Stack stack) {
    if (stack.top == -1) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack elements are: ");
    for (int i = stack.top; i >= 0; i--) {
        printf("%c ", stack.data[i]);
    }
    printf("\n");
}

int main() {
    Stack stack;
    stack.top = -1;

    push(&stack, 'a');
    push(&stack, 'b');
    push(&stack, 'c');

    display(stack);

    char poppedElement = pop(&stack);
    printf("Popped element is: %c\n", poppedElement);

    display(stack);

    return 0;
}