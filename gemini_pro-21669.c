//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STACK_SIZE 1024
#define NUM_TOWERS 3

typedef struct {
    int *data;
    int top;
} stack;

void init_stack(stack *s) {
    s->data = malloc(STACK_SIZE * sizeof(int));
    s->top = -1;
}

void push(stack *s, int value) {
    if (s->top == STACK_SIZE - 1) {
        fprintf(stderr, "Error: stack overflow\n");
        exit(EXIT_FAILURE);
    }
    s->data[++s->top] = value;
}

int pop(stack *s) {
    if (s->top == -1) {
        fprintf(stderr, "Error: stack underflow\n");
        exit(EXIT_FAILURE);
    }
    return s->data[s->top--];
}

int main() {
    stack towers[NUM_TOWERS];
    for (int i = 0; i < NUM_TOWERS; i++) {
        init_stack(&towers[i]);
    }

    int num_disks;
    printf("Enter the number of disks: ");
    scanf("%d", &num_disks);

    for (int i = num_disks; i > 0; i--) {
        push(&towers[0], i);
    }

    int num_moves = 0;
    while (towers[2].top != num_disks) {
        int source, destination;
        printf("Enter the source tower (1, 2, or 3): ");
        scanf("%d", &source);
        printf("Enter the destination tower (1, 2, or 3): ");
        scanf("%d", &destination);

        if (source < 1 || source > NUM_TOWERS || destination < 1 || destination > NUM_TOWERS) {
            fprintf(stderr, "Error: invalid tower number\n");
            continue;
        }

        if (towers[source - 1].top == -1) {
            fprintf(stderr, "Error: source tower is empty\n");
            continue;
        }

        if (towers[destination - 1].top != -1 && towers[destination - 1].data[towers[destination - 1].top] < towers[source - 1].data[towers[source - 1].top]) {
            fprintf(stderr, "Error: destination tower has a smaller disk on top\n");
            continue;
        }

        int disk = pop(&towers[source - 1]);
        push(&towers[destination - 1], disk);

        num_moves++;
    }

    printf("The tower of hanoi has been solved in %d moves\n", num_moves);

    for (int i = 0; i < NUM_TOWERS; i++) {
        free(towers[i].data);
    }

    return 0;
}