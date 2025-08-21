//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define MAX_DISKS 10

typedef struct {
    int top;
    int capacity;
    int *stack;
} Stack;

void push(Stack *s, int value) {
    if (s->top >= s->capacity) {
        printf("Error: Stack overflow\n");
        exit(1);
    }
    s->stack[++s->top] = value;
}

int pop(Stack *s) {
    if (s->top <= 0) {
        printf("Error: Stack underflow\n");
        exit(1);
    }
    return s->stack[s->top--];
}

void print_stack(Stack *s) {
    printf("Stack: ");
    for (int i = s->top; i >= 0; i--) {
        printf("%d ", s->stack[i]);
    }
    printf("\n");
}

void tower_of_hanoi(int n, char from_rod, char to_rod, char aux_rod) {
    Stack stack1, stack2, stack3;
    stack1.top = -1;
    stack2.top = -1;
    stack3.top = -1;

    stack1.capacity = MAX_DISKS;
    stack1.stack = (int *) malloc(stack1.capacity * sizeof(int));

    stack2.capacity = MAX_DISKS;
    stack2.stack = (int *) malloc(stack2.capacity * sizeof(int));

    stack3.capacity = MAX_DISKS;
    stack3.stack = (int *) malloc(stack3.capacity * sizeof(int));

    int i;
    for (i = n; i >= 1; i--) {
        push(&stack1, i);
    }

    printf("Initial configuration:\n");
    print_stack(&stack1);

    tower_of_hanoi_helper(&stack1, &stack2, &stack3, n);

    printf("Final configuration:\n");
    print_stack(&stack2);

    free(stack1.stack);
    free(stack2.stack);
    free(stack3.stack);
}

void tower_of_hanoi_helper(Stack *from_stack, Stack *to_stack, Stack *aux_stack, int n) {
    if (n == 1) {
        push(to_stack, pop(from_stack));
        return;
    }

    tower_of_hanoi_helper(from_stack, aux_stack, to_stack, n - 1);

    push(to_stack, pop(aux_stack));
    push(aux_stack, pop(from_stack));
}

int main() {
    int n;
    printf("Enter the number of disks: ");
    scanf("%d", &n);

    tower_of_hanoi(n, 'A', 'C', 'B');

    return 0;
}