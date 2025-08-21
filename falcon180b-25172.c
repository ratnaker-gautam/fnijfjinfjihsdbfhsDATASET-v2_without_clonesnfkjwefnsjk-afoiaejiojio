//Falcon-180B DATASET v1.0 Category: Educational ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char data[MAX_SIZE];
    int top;
} Stack;

void init(Stack *s) {
    s->top = -1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

int isFull(Stack *s) {
    return s->top == MAX_SIZE - 1;
}

void push(Stack *s, char c) {
    if (isFull(s)) {
        printf("Stack overflow\n");
        return;
    }
    s->data[++s->top] = c;
}

char pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack underflow\n");
        return '\0';
    }
    return s->data[s->top--];
}

int main() {
    Stack s;
    init(&s);

    push(&s, 'a');
    push(&s, 'b');
    push(&s, 'c');

    printf("%c\n", pop(&s));
    printf("%c\n", pop(&s));

    push(&s, 'd');
    push(&s, 'e');

    printf("%c\n", pop(&s));
    printf("%c\n", pop(&s));
    printf("%c\n", pop(&s));
    printf("%c\n", pop(&s));

    return 0;
}