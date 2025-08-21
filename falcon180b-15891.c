//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char data[MAX_SIZE];
    int top;
} Stack;

void push(Stack* stack, char item) {
    if (stack->top == MAX_SIZE - 1) {
        printf("Oh no, my love! The stack is full and I cannot push %c onto it.\n", item);
        return;
    }
    stack->data[++stack->top] = item;
    printf("With all my heart, I push %c onto the stack for you.\n", item);
}

char pop(Stack* stack) {
    if (stack->top == -1) {
        printf("Alas, my darling! The stack is empty and I cannot pop anything from it.\n");
        return '\0';
    }
    char item = stack->data[stack->top--];
    printf("In the name of love, I pop %c from the stack for you.\n", item);
    return item;
}

void display(Stack stack) {
    printf("My dearest, here is the stack I have prepared for you:\n");
    for (int i = stack.top; i >= 0; i--) {
        printf("%c ", stack.data[i]);
    }
    printf("\n");
}

int main() {
    Stack stack;
    stack.top = -1;

    push(&stack, 'R');
    push(&stack, 'O');
    push(&stack, 'S');
    push(&stack, 'E');

    display(stack);

    char item = pop(&stack);
    printf("This %c is a symbol of my love for you.\n", item);

    return 0;
}