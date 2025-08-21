//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 20
#define STACK_SIZE 100

int towers[3][MAX_DISKS];
int top[3] = {0};
int num_disks;
int start_pos = 1;
int end_pos = 3;
int moves = 0;

void push(int stack[], int *top, int value) {
    if (*top >= STACK_SIZE) {
        printf("Stack overflow\n");
        exit(0);
    }
    stack[*top] = value;
    (*top)++;
}

int pop(int stack[], int *top) {
    if (*top <= 0) {
        printf("Stack underflow\n");
        exit(0);
    }
    return stack[*top - 1];
    (*top)--;
}

void move_disk(int from, int to) {
    int temp = pop(towers[from], &top[from]);
    push(towers[to], &top[to], temp);
    printf("Move disk %d from tower %d to tower %d\n", temp, from, to);
    moves++;
}

void print_towers() {
    int i;
    for (i = 0; i < num_disks; i++) {
        printf("Tower 1: ");
        while (top[1] > 0) {
            printf("%d ", pop(towers[1], &top[1]));
        }
        printf("\n");
        printf("Tower 2: ");
        while (top[2] > 0) {
            printf("%d ", pop(towers[2], &top[2]));
        }
        printf("\n");
        printf("Tower 3: ");
        while (top[3] > 0) {
            printf("%d ", pop(towers[3], &top[3]));
        }
        printf("\n\n");
        push(towers[1], &top[1], i + 1);
        push(towers[2], &top[2], i + 1);
        push(towers[3], &top[3], i + 1);
    }
}

int main() {
    int i;
    srand(time(NULL));
    num_disks = rand() % (MAX_DISKS - 1) + 3;
    printf("Number of disks: %d\n", num_disks);
    for (i = num_disks; i >= 1; i--) {
        push(towers[start_pos], &top[start_pos], i);
    }
    print_towers();
    move_disk(start_pos, end_pos);
    print_towers();
    system("pause");
    return 0;
}