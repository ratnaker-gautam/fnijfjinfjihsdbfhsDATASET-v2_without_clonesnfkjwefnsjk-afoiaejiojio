//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char data[MAX_SIZE];
    int top;
} Stack;

void init(Stack* s) {
    s->top = -1;
}

int is_empty(Stack* s) {
    return s->top == -1;
}

int is_full(Stack* s) {
    return s->top == MAX_SIZE - 1;
}

void push(Stack* s, char c) {
    if (is_full(s)) {
        printf("Error: Stack overflow\n");
        exit(1);
    }
    s->top++;
    s->data[s->top] = c;
}

char pop(Stack* s) {
    if (is_empty(s)) {
        printf("Error: Stack underflow\n");
        exit(1);
    }
    char c = s->data[s->top];
    s->top--;
    return c;
}

void print_stack(Stack* s) {
    if (is_empty(s)) {
        printf("Empty stack\n");
        return;
    }
    printf("Stack elements: ");
    for (int i = s->top; i >= 0; i--) {
        printf("%c ", s->data[i]);
    }
    printf("\n");
}

int main() {
    Stack s;
    init(&s);

    push(&s, 'A');
    push(&s, 'B');
    push(&s, 'C');
    push(&s, 'D');

    print_stack(&s);

    char c = pop(&s);
    printf("Popped element: %c\n", c);

    print_stack(&s);

    return 0;
}