//Falcon-180B DATASET v1.0 Category: Error handling ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int top;
} Stack;

void init_stack(Stack *s) {
    s->top = -1;
}

bool is_empty(Stack *s) {
    return s->top == -1;
}

bool is_full(Stack *s) {
    return s->top == MAX_SIZE - 1;
}

void push(Stack *s, int data) {
    if (is_full(s)) {
        printf("Error: Stack overflow!\n");
        exit(1);
    }
    s->data[++s->top] = data;
}

int pop(Stack *s) {
    if (is_empty(s)) {
        printf("Error: Stack underflow!\n");
        exit(1);
    }
    return s->data[s->top--];
}

void print_stack(Stack *s) {
    if (is_empty(s)) {
        printf("Stack is empty.\n");
    } else {
        printf("Stack elements: ");
        for (int i = s->top; i >= 0; i--) {
            printf("%d ", s->data[i]);
        }
        printf("\n");
    }
}

int main() {
    Stack s;
    init_stack(&s);

    push(&s, 10);
    push(&s, 20);
    push(&s, 30);
    push(&s, 40);

    print_stack(&s);

    int popped_data = pop(&s);
    printf("Popped data: %d\n", popped_data);

    print_stack(&s);

    popped_data = pop(&s);
    printf("Popped data: %d\n", popped_data);

    print_stack(&s);

    popped_data = pop(&s);
    printf("Popped data: %d\n", popped_data);

    print_stack(&s);

    popped_data = pop(&s);
    printf("Popped data: %d\n", popped_data);

    print_stack(&s);

    popped_data = pop(&s);
    printf("Popped data: %d\n", popped_data);

    print_stack(&s);

    return 0;
}