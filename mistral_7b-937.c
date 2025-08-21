//MISTRAL-7B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of disks allowed
#define MAX_DISKS 10

// Global variables for towers and source disk
int source = 1, destination = 3, auxiliary = 2;

// Function to print the moves required to move disks from source to destination
void hanoi(int num_disks, char source, char destination, char auxiliary) {
    if (num_disks > 0) {
        // Move num_disks - 1 disks from source to auxiliary, so they are out of the way
        hanoi(num_disks - 1, source, auxiliary, destination);

        // Move the source disk to destination
        printf("Move disk %d from tower %c to tower %c\n", num_disks, source + 'A' - 1, destination + 'A' - 1);

        // Move the num_disks - 1 disks that we left on auxiliary to destination
        hanoi(num_disks - 1, auxiliary, destination, source);
    }
}

int main() {
    int num_disks = 5; // User can input the number of disks

    // Check for valid input
    if (num_disks < 1 || num_disks > MAX_DISKS) {
        printf("Invalid number of disks. Please enter a number between 1 and %d.\n", MAX_DISKS);
        return 1;
    }

    // Initialize towers with given disks
    char towers[3][MAX_DISKS + 1];
    for (int i = 0; i < MAX_DISKS; i++) {
        towers[source - 1][i] = i + 'A';
    }

    // Print initial state of the towers
    printf("Initial state of the towers:\n");
    for (int i = 0; i < 3; i++) {
        printf("Tower %c: ", 'A' + i);
        for (int j = 0; j < MAX_DISKS; j++) {
            printf("%c ", towers[i][j]);
        }
        printf("\n");
    }

    // Call the hanoi function to find the moves required to move all disks from source to destination
    hanoi(num_disks, source, destination, auxiliary);

    // Print the final state of the towers after moving all disks
    printf("Final state of the towers:\n");
    for (int i = 0; i < 3; i++) {
        printf("Tower %c: ", 'A' + i);
        for (int j = 0; j < MAX_DISKS; j++) {
            printf("%c ", towers[i][j]);
        }
        printf("\n");
    }

    return 0;
}