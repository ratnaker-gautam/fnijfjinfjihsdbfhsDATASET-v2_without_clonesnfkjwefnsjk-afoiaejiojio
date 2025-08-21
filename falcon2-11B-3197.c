//Falcon2-11B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

// Define the number of disks
#define DISKS 5

// Define the size of the arrays
#define MAX_DISKS 10
#define MAX_MOVES 1000

// Define the source, auxiliary, and destination stacks
int disks[MAX_DISKS], aux[MAX_DISKS], dest[MAX_DISKS];

// Function to move a disk from source to destination
void moveDisk(int source, int destination, int aux) {
    // Check if there are enough disks in the source stack
    if (source >= DISKS) {
        printf("There are not enough disks in the source stack.\n");
        return;
    }

    // Check if there is a disk on the auxiliary stack
    if (aux == 0) {
        printf("There is no disk on the auxiliary stack.\n");
        return;
    }

    // Check if there is a disk on the destination stack
    if (destination >= DISKS) {
        printf("There are not enough disks on the destination stack.\n");
        return;
    }

    // Move the disk from the source stack to the auxiliary stack
    disks[source] = disks[aux];

    // Move the disk from the auxiliary stack to the destination stack
    disks[destination] = disks[aux];

    // Move the disk from the auxiliary stack to the source stack
    disks[aux] = disks[source];

    // Print the updated stacks
    printf("Source stack: ");
    for (int i = 0; i < DISKS; i++) {
        printf("%d ", disks[i]);
    }
    printf("\nAuxiliary stack: ");
    for (int i = 0; i < DISKS; i++) {
        printf("%d ", disks[i]);
    }
    printf("\nDestination stack: ");
    for (int i = 0; i < DISKS; i++) {
        printf("%d ", disks[i]);
    }
    printf("\n");
}

// Function to move all disks from source to destination
void solve(int source, int destination, int aux) {
    // Base case: There are no more disks to move
    if (source == destination) {
        printf("Success! All disks have been moved from the source stack to the destination stack.\n");
        return;
    }

    // Move the top disk from the source stack to the auxiliary stack
    moveDisk(source, aux, source);

    // Recursively call the solve function with the updated stacks
    solve(source, destination, aux);

    // Move the top disk from the auxiliary stack to the destination stack
    moveDisk(aux, destination, aux);
}

int main() {
    // Initialize the stacks
    for (int i = 0; i < DISKS; i++) {
        disks[i] = i + 1;
    }

    // Call the solve function to move all disks from the source stack to the destination stack
    solve(0, DISKS, 0);

    return 0;
}