//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_DISKS 4

// Function prototypes
void* move_tower(void* arg);
void print_tower(int n, char from, char to, char aux);

int main() {
    pthread_t threads[NUM_DISKS];
    int towers[3][NUM_DISKS];

    // Initialize towers
    for (int i = 0; i < NUM_DISKS; i++) {
        towers[0][i] = i;
    }

    for (int i = 0; i < NUM_DISKS - 1; i++) {
        towers[1][i] = 0;
    }

    for (int i = 0; i < NUM_DISKS - 1; i++) {
        towers[2][i] = 0;
    }

    // Create threads
    for (int i = 0; i < NUM_DISKS; i++) {
        pthread_create(&threads[i], NULL, move_tower, (void*)i);
    }

    // Join threads
    for (int i = 0; i < NUM_DISKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void* move_tower(void* arg) {
    int disk = *(int*)arg;

    while (disk > 0) {
        print_tower(disk, 'A', 'C', 'B');
        disk--;

        print_tower(disk, 'C', 'B', 'A');
        disk--;

        print_tower(disk, 'B', 'A', 'C');
        disk--;
    }

    pthread_exit(0);
}

void print_tower(int n, char from, char to, char aux) {
    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", from, to);
        return;
    }

    print_tower(n - 1, from, aux, to);

    printf("Move disk %d from %c to %c\n", n, from, to);

    print_tower(n - 1, aux, to, from);
}