//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 10

void print_tower(int n, char tower[], int from, int to) {
    int i;
    for (i = 0; i < n; i++) {
        if (i >= from && i <= to) {
            printf("*");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

void move_disk(int n, char tower[], int from, int to, int aux) {
    if (n == 1) {
        printf("Move disk 1 from %d to %d\n", from, to);
        return;
    }

    move_disk(n - 1, tower, from, aux, to);

    printf("Move disk %d from %d to %d\n", n, from, to);

    move_disk(n - 1, tower, aux, to, from);
}

void hanoi(int n, char tower[], int from, int to, int aux) {
    if (n == 1) {
        printf("Move disk 1 from %d to %d\n", from, to);
        return;
    }

    hanoi(n - 1, tower, from, aux, to);

    printf("Move disk %d from %d to %d\n", n, from, to);

    hanoi(n - 1, tower, aux, to, from);
}

int main(void) {
    int n;
    char tower[MAX_DISKS];
    srand(time(NULL));
    n = rand() % (MAX_DISKS - 1) + 1;

    printf("Tower of Hanoi with %d disks:\n", n);

    int i;
    for (i = n; i >= 1; i--) {
        tower[i] = 'A' + i;
    }

    for (i = 0; i < n; i++) {
        printf("Disk %d is initially on peg %c\n", i + 1, tower[i] + 'A');
    }

    hanoi(n, tower, 'A', 'C', 'B');

    return 0;
}