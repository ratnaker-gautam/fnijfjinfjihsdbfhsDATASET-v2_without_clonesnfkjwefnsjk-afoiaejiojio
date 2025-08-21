//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

// Function to move a disk from one pole to another
void moveDisk(int n, int fromTower, int toTower, int auxTower) {
    // Base case: no more disks to move
    if (n == 0)
        return;

    // Recursive case: move the top n - 1 disks from the fromTower to the auxTower
    moveDisk(n - 1, fromTower, auxTower, toTower);

    // Print the move
    printf("Move disk %d from tower %d to tower %d\n", n, fromTower, toTower);

    // Move the last disk from the fromTower to the toTower
    moveDisk(n - 1, auxTower, toTower, fromTower);
}

// Function to solve the Tower of Hanoi problem
void towerOfHanoi(int n, int fromTower, int toTower, int auxTower) {
    // Base case: no more disks to move
    if (n == 0)
        return;

    // Recursive case: move the top n - 1 disks from the fromTower to the auxTower
    towerOfHanoi(n - 1, fromTower, auxTower, toTower);

    // Print the move
    printf("Move disk %d from tower %d to tower %d\n", n, fromTower, toTower);

    // Move the last disk from the fromTower to the toTower
    towerOfHanoi(n - 1, auxTower, toTower, fromTower);
}

// Main function
int main() {
    // Number of disks
    int n = 3;

    // Towers
    int fromTower = 1;
    int toTower = 3;
    int auxTower = 2;

    // Solve the Tower of Hanoi problem
    towerOfHanoi(n, fromTower, toTower, auxTower);

    return 0;
}