//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 100
#define MAX_MOVES 1000
#define STACK_SIZE 1000

void push(int* stack, int top, int value) {
    if (top == STACK_SIZE - 1) {
        printf("Error: Stack overflow\n");
        exit(1);
    }
    stack[++top] = value;
}

int pop(int* stack, int top) {
    if (top == -1) {
        printf("Error: Stack underflow\n");
        exit(1);
    }
    return stack[top--];
}

void print_stack(int* stack, int top) {
    printf("Stack: ");
    for (int i = top; i >= 0; --i) {
        printf("%d ", stack[i]);
    }
    printf("\n");
}

void move_tower(int n, char from_rod, char to_rod, char aux_rod, int* stack, int top) {
    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", from_rod, to_rod);
        push(stack, top, n);
        return;
    }
    move_tower(n - 1, from_rod, aux_rod, to_rod, stack, top);
    printf("Move disk %d from %c to %c\n", n, from_rod, to_rod);
    push(stack, top, n);
}

int main() {
    srand(time(NULL));
    int n = rand() % (MAX_DISKS + 1) + 1;
    printf("Solving Tower of Hanoi problem with %d disks...\n", n);
    char rods[] = {'A', 'B', 'C'};
    int top = -1;
    int* stack = malloc(STACK_SIZE * sizeof(int));
    if (stack == NULL) {
        printf("Error: Memory allocation failed\n");
        exit(1);
    }
    move_tower(n, 'A', 'C', 'B', stack, top);
    while (top >= 0) {
        print_stack(stack, top);
        int disk = pop(stack, top);
        printf("Move disk %d from %c to %c\n", disk, rods[top % 3], rods[(top + 1) % 3]);
        push(stack, ++top, disk);
    }
    free(stack);
    return 0;
}