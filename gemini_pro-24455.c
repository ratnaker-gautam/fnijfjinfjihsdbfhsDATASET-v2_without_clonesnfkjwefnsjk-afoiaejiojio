//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define STACK_SIZE 100

typedef struct {
    int top;
    int items[STACK_SIZE];
} Stack;

void push(Stack *s, int item) {
    if (s->top == STACK_SIZE - 1) {
        printf("Stack is full.\n");
    } else {
        s->items[++s->top] = item;
    }
}

int pop(Stack *s) {
    if (s->top == -1) {
        printf("Stack is empty.\n");
        return -1;
    } else {
        return s->items[s->top--];
    }
}

int main() {
    int n;
    Stack s1, s2, s3;
    s1.top = -1;
    s2.top = -1;
    s3.top = -1;

    printf("Enter the number of disks: ");
    scanf("%d", &n);

    for (int i = n; i >= 1; i--) {
        push(&s1, i);
    }

    toh(&s1, &s2, &s3, n);

    return 0;
}

void toh(Stack *s1, Stack *s2, Stack *s3, int n) {
    if (n == 1) {
        push(s3, pop(s1));
    } else {
        toh(s1, s3, s2, n - 1);
        push(s3, pop(s1));
        toh(s2, s1, s3, n - 1);
    }
}