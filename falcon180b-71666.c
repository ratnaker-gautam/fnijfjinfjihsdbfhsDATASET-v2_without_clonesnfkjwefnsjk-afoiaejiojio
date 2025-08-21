//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char data[MAX_SIZE];
    int top;
} Stack;

void init(Stack* stack) {
    stack->top = -1;
}

int is_empty(Stack* stack) {
    return stack->top == -1;
}

int is_full(Stack* stack) {
    return stack->top == MAX_SIZE - 1;
}

void push(Stack* stack, char element) {
    if (is_full(stack)) {
        printf("Stack overflow\n");
        return;
    }
    stack->data[++stack->top] = element;
}

char pop(Stack* stack) {
    if (is_empty(stack)) {
        printf("Stack underflow\n");
        return '\0';
    }
    return stack->data[stack->top--];
}

char peek(Stack* stack) {
    if (is_empty(stack)) {
        printf("Stack is empty\n");
        return '\0';
    }
    return stack->data[stack->top];
}

void print_stack(Stack* stack) {
    if (is_empty(stack)) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack elements are: ");
    for (int i = stack->top; i >= 0; i--) {
        printf("%c ", stack->data[i]);
    }
    printf("\n");
}

int main() {
    Stack stack;
    init(&stack);

    push(&stack, 'a');
    push(&stack, 'b');
    push(&stack, 'c');

    print_stack(&stack);

    char popped_element = pop(&stack);
    printf("Popped element is: %c\n", popped_element);

    print_stack(&stack);

    return 0;
}