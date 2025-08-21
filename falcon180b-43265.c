//Falcon-180B DATASET v1.0 Category: Educational ; Style: brave
#include <stdio.h>

#define MAX_SIZE 100

void push(int *stack, int *top, int value) {
    if (*top == MAX_SIZE - 1) {
        printf("Stack Overflow!\n");
        return;
    }
    *top += 1;
    stack[*top] = value;
}

void pop(int *stack, int *top) {
    if (*top == -1) {
        printf("Stack Underflow!\n");
        return;
    }
    *top -= 1;
}

void display(int *stack, int top) {
    if (top == -1) {
        printf("Empty Stack!\n");
        return;
    }
    printf("Elements in the stack are: ");
    for (int i = top; i >= 0; i--) {
        printf("%d ", stack[i]);
    }
    printf("\n");
}

int main() {
    int stack[MAX_SIZE], top = -1;

    push(stack, &top, 10);
    push(stack, &top, 20);
    push(stack, &top, 30);

    display(stack, top);

    pop(stack, &top);
    display(stack, top);

    push(stack, &top, 40);
    display(stack, top);

    return 0;
}