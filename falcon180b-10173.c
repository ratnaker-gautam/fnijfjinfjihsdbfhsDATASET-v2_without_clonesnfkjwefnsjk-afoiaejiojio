//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 10
#define STACK_SIZE 100

typedef struct {
    int top;
    int stack[STACK_SIZE];
} Stack;

void push(Stack* s, int value) {
    if (s->top >= STACK_SIZE - 1) {
        printf("Stack overflow\n");
        exit(1);
    }
    s->stack[++s->top] = value;
}

int pop(Stack* s) {
    if (s->top < 0) {
        printf("Stack underflow\n");
        exit(1);
    }
    return s->stack[s->top--];
}

void print_stack(Stack* s) {
    printf("Stack: ");
    for (int i = s->top; i >= 0; i--) {
        printf("%d ", s->stack[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int n = rand() % MAX_DISKS + 1;
    printf("Number of disks: %d\n", n);

    char from_rod, to_rod, aux_rod;
    printf("Enter the rods (A, B, C): ");
    scanf("%c%c%c", &from_rod, &to_rod, &aux_rod);

    Stack stack;
    stack.top = -1;

    move_disks(n, from_rod, to_rod, aux_rod, &stack);

    return 0;
}

void move_disks(int n, char from_rod, char to_rod, char aux_rod, Stack* s) {
    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", from_rod, to_rod);
        return;
    }

    char temp_rod = aux_rod;
    move_disks(n - 1, from_rod, temp_rod, to_rod, s);
    printf("Move disk %d from %c to %c\n", n, from_rod, to_rod);
    move_disks(n - 1, temp_rod, to_rod, aux_rod, s);
}