//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: artistic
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
    s->data[++s->top] = c;
}

char pop(Stack* s) {
    if (is_empty(s)) {
        printf("Error: Stack underflow\n");
        exit(1);
    }
    return s->data[s->top--];
}

void print(Stack* s) {
    if (is_empty(s)) {
        printf("Empty stack\n");
    } else {
        printf("Stack: ");
        for (int i = s->top; i >= 0; i--) {
            printf("%c", s->data[i]);
        }
        printf("\n");
    }
}

int main() {
    Stack s;
    init(&s);

    push(&s, 'a');
    push(&s, 'b');
    push(&s, 'c');

    print(&s);

    char c = pop(&s);
    printf("Popped character: %c\n", c);

    print(&s);

    return 0;
}