//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_DISKS 10
#define DELAY 100000 // 100ms delay

typedef struct {
    int top;
    int capacity;
    int *stack;
} Stack;

void push(Stack *s, int value) {
    if (s->top == s->capacity - 1) {
        printf("Error: Stack overflow\n");
        exit(1);
    }
    s->stack[++s->top] = value;
}

int pop(Stack *s) {
    if (s->top == -1) {
        printf("Error: Stack underflow\n");
        exit(1);
    }
    return s->stack[s->top--];
}

void print_stack(Stack s) {
    for (int i = s.top; i >= 0; i--) {
        printf("%d ", s.stack[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int num_disks = rand() % (MAX_DISKS + 1);
    printf("Number of disks: %d\n", num_disks);

    Stack source, target, auxiliary;
    source.top = -1;
    target.top = -1;
    auxiliary.top = -1;

    source.capacity = num_disks;
    source.stack = malloc(num_disks * sizeof(int));
    target.capacity = num_disks;
    target.stack = malloc(num_disks * sizeof(int));
    auxiliary.capacity = num_disks;
    auxiliary.stack = malloc(num_disks * sizeof(int));

    for (int i = num_disks - 1; i >= 0; i--) {
        push(&source, i + 1);
    }

    for (int i = 0; i < num_disks; i++) {
        push(&target, 0);
    }

    move_disks(num_disks, &source, &target, &auxiliary);

    free(source.stack);
    free(target.stack);
    free(auxiliary.stack);

    return 0;
}

void move_disks(int n, Stack *source, Stack *target, Stack *auxiliary) {
    if (n == 1) {
        push(target, pop(source));
        return;
    }

    move_disks(n - 1, source, auxiliary, target);
    push(target, pop(source));
    move_disks(n - 1, auxiliary, target, source);
}