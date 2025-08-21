//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 1000 // maximum number of disks
#define DELAY 100000 // delay in microseconds

void move_tower(int n, char from_rod, char to_rod, char aux_rod) {
    printf("Move disk %d from rod %c to rod %c using rod %c as auxiliary\n", n, from_rod, to_rod, aux_rod);
    fflush(stdout);
    usleep(DELAY);
}

void print_tower(int n, char rod) {
    printf("Rod %c has %d disks\n", rod, n);
    fflush(stdout);
    usleep(DELAY);
}

int main() {
    int n;
    char from_rod, to_rod, aux_rod;
    srand(time(NULL));
    n = rand() % MAX_DISKS + 1; // random number of disks

    printf("Tower of Hanoi problem with %d disks\n", n);
    fflush(stdout);
    usleep(DELAY);

    printf("Initial configuration:\n");
    for (int i = n; i > 0; i--) {
        printf("Disk %d is on rod A\n", i);
        fflush(stdout);
        usleep(DELAY);
    }

    printf("\n");
    fflush(stdout);
    usleep(DELAY);

    for (int i = n; i > 0; i--) {
        move_tower(i, 'A', 'C', 'B');
    }

    printf("\n");
    fflush(stdout);
    usleep(DELAY);

    for (int i = n; i > 0; i--) {
        move_tower(i, 'C', 'B', 'A');
    }

    printf("\n");
    fflush(stdout);
    usleep(DELAY);

    for (int i = n; i > 0; i--) {
        move_tower(i, 'B', 'A', 'C');
    }

    printf("\n");
    fflush(stdout);
    usleep(DELAY);

    printf("Final configuration:\n");
    for (int i = n; i > 0; i--) {
        printf("Disk %d is on rod C\n", i);
        fflush(stdout);
        usleep(DELAY);
    }

    return 0;
}