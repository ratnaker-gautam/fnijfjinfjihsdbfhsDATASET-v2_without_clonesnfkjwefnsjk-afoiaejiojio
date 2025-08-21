//Falcon2-11B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: rigorous
#include <stdio.h>

// Constants for the number of disks and towers
#define NUM_DISKS 3
#define NUM_TOWERS 3

// Function to move a disk from one tower to another
void moveDisk(int fromTower, int toTower, int disk) {
    printf("Move disk %d from tower %d to tower %d\n", disk, fromTower, toTower);
}

// Function to solve the Tower of Hanoi problem
void solveHanoi(int numDisks, int towers, int sourceTower, int targetTower) {
    int disks[numDisks];
    
    // Initialize disks on source tower
    for (int i = 0; i < numDisks; i++) {
        disks[i] = i + 1;
    }
    
    // Solve the problem using recursive calls
    if (towers > 1) {
        // Move the largest disk to target tower
        if (numDisks > 1) {
            moveDisk(sourceTower, targetTower, numDisks - 1);
        }
        
        // Move the remaining disks from source tower to auxiliary tower
        moveDisk(sourceTower, towers - 1, 0);
        
        // Move the remaining disks from auxiliary tower to target tower
        if (numDisks > 2) {
            moveDisk(towers - 1, targetTower, 0);
        }
        
        // Move the largest disk from auxiliary tower to target tower
        if (numDisks > 1) {
            moveDisk(towers - 1, targetTower, numDisks - 1);
        }
        
        // Recursively solve the problem for the remaining disks
        solveHanoi(numDisks - 1, towers - 1, sourceTower, targetTower);
    }
}

// Main function to run the program
int main() {
    solveHanoi(NUM_DISKS, NUM_TOWERS, 0, 2);
    return 0;
}