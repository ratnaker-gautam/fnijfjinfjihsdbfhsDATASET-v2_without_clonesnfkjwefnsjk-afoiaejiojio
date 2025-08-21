//Code Llama-13B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: cheerful
/*
 * Tower of Hanoi: Cheerful Edition
 *
 * Author: [Your Name]
 * Date:   [Current Date]
 */

#include <stdio.h>
#include <stdlib.h>

// Define the number of disks
#define NUM_DISKS 3

// Define the names of the towers
#define TOWER_A 'A'
#define TOWER_B 'B'
#define TOWER_C 'C'

// Define the colors of the towers
#define COLOR_A "\033[31m"
#define COLOR_B "\033[32m"
#define COLOR_C "\033[33m"
#define COLOR_RESET "\033[0m"

// Define the function to move a disk
void moveDisk(int disk, char from, char to) {
    printf("Moving disk %d from %c to %c\n", disk, from, to);
}

// Define the function to print the state of the towers
void printTowers(int disk) {
    printf(COLOR_A "A: ");
    for (int i = 0; i < disk; i++) {
        printf("o ");
    }
    printf(COLOR_RESET);

    printf(COLOR_B "B: ");
    for (int i = 0; i < disk; i++) {
        printf("o ");
    }
    printf(COLOR_RESET);

    printf(COLOR_C "C: ");
    for (int i = 0; i < disk; i++) {
        printf("o ");
    }
    printf(COLOR_RESET);
}

// Define the function to solve the Tower of Hanoi problem
void solveTowerOfHanoi(int disk) {
    // Base case: no disks
    if (disk == 0) {
        return;
    }

    // Move the top disk from A to C
    moveDisk(disk, TOWER_A, TOWER_C);
    printTowers(disk - 1);

    // Recursive call: solve the problem for the remaining disks
    solveTowerOfHanoi(disk - 1);

    // Move the top disk from C to B
    moveDisk(disk, TOWER_C, TOWER_B);
    printTowers(disk - 1);

    // Move the top disk from B to A
    moveDisk(disk, TOWER_B, TOWER_A);
    printTowers(disk - 1);
}

int main() {
    // Print the initial state of the towers
    printTowers(NUM_DISKS);

    // Solve the Tower of Hanoi problem
    solveTowerOfHanoi(NUM_DISKS);

    // Print the final state of the towers
    printTowers(0);

    return 0;
}