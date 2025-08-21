//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define STACK_SIZE 1000
#define NUM_DISKS 3

int main() {
    int stack[STACK_SIZE];
    int top = -1;
    int source = 0, destination = 2;
    int i, j;
    clock_t start_time, end_time;

    start_time = clock();

    for (i = NUM_DISKS - 1; i >= 0; i--) {
        push(stack, &top, source, destination, i);
        printf("Move disk %d from rod %c to rod %c\n", i + 1, 'A' + source, 'C' + destination);
        if (source == destination) {
            destination++;
            if (destination > 2) {
                destination = 0;
            }
        } else if (source < destination) {
            source++;
        } else {
            destination--;
        }
    }

    end_time = clock();
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Total time taken: %lf seconds\n", elapsed_time);

    return 0;
}

void push(int stack[], int *top, int source, int destination, int disk) {
    if (*top >= STACK_SIZE - 1) {
        printf("Stack Overflow\n");
        exit(0);
    }
    stack[*top + 1] = disk;
    printf("Push disk %d onto stack %c\n", disk, 'A' + source);
    (*top)++;
}

void pop(int stack[], int *top, int destination) {
    if (*top <= 0) {
        printf("Stack Underflow\n");
        exit(0);
    }
    printf("Pop disk from stack %c\n", 'C' + destination);
    (*top)--;
}

void move(int stack[], int *top, int source, int destination, int num_disks) {
    if (num_disks == 1) {
        pop(stack, top, destination);
    } else {
        push(stack, top, source, destination, num_disks);
        move(stack, top, source, (destination + 1) % 3, num_disks - 1);
    }
}