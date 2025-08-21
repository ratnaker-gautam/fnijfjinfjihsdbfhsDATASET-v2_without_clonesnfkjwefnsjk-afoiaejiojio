//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_DISKS 10

typedef struct {
    int top;
    int *stack;
} Stack;

void create_stack(Stack *s, int size) {
    s->top = -1;
    s->stack = (int *)malloc(size * sizeof(int));
}

void push(Stack *s, int value) {
    if (s->top >= MAX_DISKS - 1) {
        printf("Stack overflow\n");
        exit(1);
    }
    s->stack[++s->top] = value;
}

int pop(Stack *s) {
    if (s->top < 0) {
        printf("Stack underflow\n");
        exit(1);
    }
    return s->stack[s->top--];
}

bool is_empty(Stack *s) {
    return s->top == -1;
}

void move_disk(Stack *from, Stack *to, int n) {
    if (n == 1) {
        push(to, pop(from));
    } else {
        move_disk(from, to, n - 1);
        push(to, pop(from));
        move_disk(from, to, n - 1);
    }
}

int main() {
    Stack from, to, temp;
    int n;

    printf("Enter the number of disks: ");
    scanf("%d", &n);

    create_stack(&from, n);
    create_stack(&to, n);
    create_stack(&temp, n);

    for (int i = n; i >= 1; i--) {
        push(&from, i);
    }

    printf("Initial state:\n");
    print_stack(&from);

    move_disk(&from, &to, n);

    printf("\nFinal state:\n");
    print_stack(&to);

    return 0;
}

void print_stack(Stack *s) {
    if (is_empty(s)) {
        printf("Empty stack\n");
    } else {
        printf("Stack elements: ");
        while (!is_empty(s)) {
            printf("%d ", pop(s));
        }
        printf("\n");
    }
}