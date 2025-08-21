//Falcon-180B DATASET v1.0 Category: Recursive ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// structure for stack
struct Stack {
    int top;
    int elements[MAX_SIZE];
};

// function to push element onto stack
void push(struct Stack* stack, int element) {
    if (stack->top == MAX_SIZE - 1) {
        printf("Stack Overflow\n");
        return;
    }
    stack->elements[++stack->top] = element;
}

// function to pop element from stack
int pop(struct Stack* stack) {
    if (stack->top == -1) {
        printf("Stack Underflow\n");
        return -1;
    }
    return stack->elements[stack->top--];
}

// function to check if stack is empty
int is_empty(struct Stack* stack) {
    return stack->top == -1;
}

// function to print stack
void print_stack(struct Stack* stack) {
    if (is_empty(stack)) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack elements:\n");
    for (int i = stack->top; i >= 0; i--) {
        printf("%d ", stack->elements[i]);
    }
    printf("\n");
}

// recursive function to reverse stack
void reverse_stack(struct Stack* stack) {
    if (is_empty(stack)) {
        return;
    }
    int element = pop(stack);
    reverse_stack(stack);
    push(stack, element);
}

int main() {
    struct Stack stack;
    stack.top = -1;

    // push elements onto stack
    push(&stack, 10);
    push(&stack, 20);
    push(&stack, 30);
    push(&stack, 40);

    // print stack
    print_stack(&stack);

    // reverse stack
    reverse_stack(&stack);

    // print reversed stack
    print_stack(&stack);

    return 0;
}