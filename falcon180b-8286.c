//Falcon-180B DATASET v1.0 Category: Recursive ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STACK_SIZE 1000

typedef struct Stack {
    int top;
    char *stack[MAX_STACK_SIZE];
} Stack;

void push(Stack *s, char *str) {
    if (s->top >= MAX_STACK_SIZE - 1) {
        printf("Stack overflow!\n");
        exit(1);
    }
    s->stack[++s->top] = strdup(str);
}

char *pop(Stack *s) {
    if (s->top <= 0) {
        printf("Stack underflow!\n");
        exit(1);
    }
    char *str = s->stack[s->top--];
    free(str);
    return str;
}

char *peek(Stack *s) {
    if (s->top <= 0) {
        printf("Stack is empty!\n");
        exit(1);
    }
    return s->stack[s->top];
}

int is_empty(Stack *s) {
    return (s->top <= 0);
}

int is_full(Stack *s) {
    return (s->top >= MAX_STACK_SIZE - 1);
}

void print_stack(Stack *s) {
    if (is_empty(s)) {
        printf("Stack is empty!\n");
        return;
    }
    printf("Stack elements:\n");
    for (int i = s->top; i >= 0; i--) {
        printf("%s\n", s->stack[i]);
    }
}

int main() {
    Stack s;
    s.top = -1;

    push(&s, "Hello");
    push(&s, "World");
    push(&s, "!");

    printf("Peek: %s\n", peek(&s));

    push(&s, "How");
    push(&s, "are");
    push(&s, "you");
    push(&s, "?");

    print_stack(&s);

    char *str1 = pop(&s);
    char *str2 = pop(&s);
    char *str3 = pop(&s);

    printf("Popped elements: %s %s %s\n", str1, str2, str3);

    push(&s, "Fine");
    push(&s, ", thank you!");

    print_stack(&s);

    return 0;
}