//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 10
#define MOVE_LEFT 1
#define MOVE_RIGHT 0

void print_tower(int n, int tower[], int from, int to, int direction) {
    int i;
    for (i = 0; i < n; i++) {
        if (i == from && direction == MOVE_LEFT) {
            printf(" ");
        } else if (i == to && direction == MOVE_RIGHT) {
            printf("X");
        } else if (i >= from && i <= to) {
            printf("*");
        } else {
            printf(" ");
        }
    }
}

void move_disk(int n, int tower[], int from, int to, int direction) {
    int temp = tower[from];
    if (direction == MOVE_LEFT) {
        tower[from] = 0;
        tower[to] = temp;
    } else {
        tower[to] = 0;
        tower[from] = temp;
    }
}

int main() {
    srand(time(NULL));
    int n = rand() % MAX_DISKS + 1;
    int tower[MAX_DISKS];
    int from = 0;
    int to = n - 1;
    int direction = MOVE_LEFT;

    printf("Tower of Hanoi with %d disks:\n", n);
    print_tower(n, tower, from, to, direction);

    while (n > 0) {
        int i;
        for (i = 0; i < n - 1; i++) {
            move_disk(n, tower, from, to, direction);
            print_tower(n, tower, from, to, direction);
            move_disk(n, tower, from, to, direction);
        }
        n--;
        from = 0;
        to = n - 1;
        direction =!direction;
        print_tower(n, tower, from, to, direction);
    }

    printf("Solved!\n");
    return 0;
}