//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISKS 10

// Function to print the disks
void print_disks(int n, int from_rod, int to_rod, int aux_rod) {
    int i;
    for (i = 0; i < n; i++) {
        if (i == from_rod)
            printf("*");
        else if (i == to_rod)
            printf("*");
        else
            printf(" ");
    }
}

// Function to move the disk from one rod to another
void move_disk(int n, int from_rod, int to_rod, int aux_rod) {
    int i;
    if (n == 1) {
        printf("\nMove disk 1 from rod %d to rod %d\n", from_rod, to_rod);
        return;
    }
    for (i = n - 1; i >= 1; i--) {
        move_disk(i, from_rod, aux_rod, to_rod);
    }
    printf("\nMove disk %d from rod %d to rod %d\n", n, from_rod, to_rod);
}

// Function to solve the Tower of Hanoi problem
void tower_of_hanoi(int n, int from_rod, int to_rod, int aux_rod) {
    int i;
    for (i = n; i >= 1; i--) {
        move_disk(i, from_rod, to_rod, aux_rod);
        sleep(1);
    }
}

// Main function
int main() {
    int n, from_rod, to_rod, aux_rod;
    srand(time(NULL));
    n = rand() % MAX_DISKS + 1;
    printf("\nTower of Hanoi Problem with %d disks\n", n);
    printf("Initial position:\n");
    print_disks(n, 1, 3, 2);
    tower_of_hanoi(n, 1, 3, 2);
    printf("\nFinal position:\n");
    print_disks(n, 3, 1, 2);
    return 0;
}