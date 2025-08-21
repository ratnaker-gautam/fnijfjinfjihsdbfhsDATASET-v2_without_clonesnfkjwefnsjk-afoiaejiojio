//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 100

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Initialize the number of disks
    int num_disks = rand() % MAX_DISKS + 1;

    // Initialize the towers
    int tower_a[MAX_DISKS], tower_b[MAX_DISKS], tower_c[MAX_DISKS];

    // Initialize the starting tower
    printf("The starting tower is tower %d.\n", rand() % 3 + 1);

    // Initialize the disks on the starting tower
    for (int i = num_disks; i > 0; i--) {
        printf("Disk %d is on tower %d.\n", i, rand() % 3 + 1);
    }

    // Solve the Tower of Hanoi problem
    int num_moves = 0;
    int target_tower = rand() % 3 + 1;
    int source_tower = rand() % 3 + 1;
    int aux_tower = rand() % 3 + 1;
    int disk_size = num_disks;

    while (disk_size > 0) {
        if (disk_size == 1) {
            printf("Move disk 1 from tower %d to tower %d.\n", source_tower, target_tower);
            num_moves++;
        } else {
            printf("Move disk %d from tower %d to tower %d.\n", disk_size, source_tower, target_tower);
            num_moves++;
            int temp_tower = aux_tower;
            aux_tower = target_tower;
            target_tower = source_tower;
            source_tower = temp_tower;
        }
        disk_size--;
    }

    printf("The Tower of Hanoi problem has been solved in %d moves.\n", num_moves);

    return 0;
}