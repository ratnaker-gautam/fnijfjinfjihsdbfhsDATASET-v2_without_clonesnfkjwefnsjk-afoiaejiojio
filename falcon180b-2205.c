//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: inquisitive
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
        printf("Stack Overflow\n");
        exit(1);
    }
    s->top++;
    s->data[s->top] = c;
}

char pop(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack Underflow\n");
        exit(1);
    }
    char c = s->data[s->top];
    s->top--;
    return c;
}

char peek(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        exit(1);
    }
    return s->data[s->top];
}

void reverse(Stack *s) {
    int i = s->top;
    int j = 0;
    char temp;
    while (i >= j) {
        temp = pop(s);
        push(s, temp);
        i--;
    }
}

int main() {
    Stack s;
    init(&s);
    push(&s, 'a');
    push(&s, 'b');
    push(&s, 'c');
    push(&s, 'd');
    printf("Original stack: ");
    while (!isEmpty(&s)) {
        printf("%c ", peek(&s));
        pop(&s);
    }
    printf("\nReversed stack: ");
    reverse(&s);
    while (!isEmpty(&s)) {
        printf("%c ", peek(&s));
        pop(&s);
    }
    return 0;
}