//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define MAX_DISKS 64

typedef struct {
    int top;
    int *stack;
} Stack;

void push(Stack *s, int value) {
    if (s->top >= MAX_DISKS) {
        printf("Error: Stack overflow\n");
        exit(1);
    }
    s->stack[++s->top] = value;
}

int pop(Stack *s) {
    if (s->top < 0) {
        printf("Error: Stack underflow\n");
        exit(1);
    }
    return s->stack[s->top--];
}

void print_stack(Stack s) {
    int i;
    for (i = s.top; i >= 0; i--) {
        printf("%d ", s.stack[i]);
    }
    printf("\n");
}

void tower_of_hanoi(int n, char from_rod, char to_rod, char aux_rod) {
    Stack stack[3];

    stack[0].top = -1;
    stack[1].top = -1;
    stack[2].top = -1;

    int i;
    for (i = n; i >= 1; i--) {
        push(&stack[0], i);
    }

    printf("Initial configuration:\n");
    print_stack(stack[0]);

    int steps = 0;
    while (steps < (1 << n) - 1) {
        if (steps % 2 == 0) {
            move_disk(&stack[0], &stack[2], &stack[1], n);
        } else {
            move_disk(&stack[1], &stack[0], &stack[2], n);
        }
        steps++;
    }

    printf("Final configuration:\n");
    print_stack(stack[2]);
}

void move_disk(Stack *from, Stack *to, Stack *aux, int n) {
    if (n == 1) {
        int disk = pop(from);
        push(to, disk);
        return;
    }

    move_disk(from, aux, to, n - 1);

    int disk = pop(from);
    push(to, disk);

    move_disk(aux, to, from, n - 1);
}

int main() {
    int n;
    printf("Enter the number of disks: ");
    scanf("%d", &n);

    tower_of_hanoi(n, 'A', 'C', 'B');

    return 0;
}