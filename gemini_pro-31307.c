//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

// Define the towers
#define NUM_TOWERS 3
char towers[NUM_TOWERS][100];

// Define the disks
#define NUM_DISKS 5
int disks[NUM_DISKS];

// Function to print the towers
void print_towers() {
    for (int i = 0; i < NUM_TOWERS; i++) {
        printf("Tower %d: ", i + 1);
        for (int j = 0; j < 100; j++) {
            if (towers[i][j] == '\0') {
                break;
            }
            printf("%c", towers[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to move a disk from one tower to another
void move_disk(int disk, int from_tower, int to_tower) {
    // Check if the move is valid
    if (towers[from_tower][disk] == '\0' || towers[to_tower][disk] != '\0') {
        printf("Invalid move!\n");
        return;
    }

    // Move the disk
    towers[to_tower][disk] = towers[from_tower][disk];
    towers[from_tower][disk] = '\0';

    // Print the towers
    print_towers();
}

// Function to solve the Tower of Hanoi problem
void solve_tower_of_hanoi(int num_disks, int from_tower, int to_tower, int aux_tower) {
    // Base case: no disks to move
    if (num_disks == 0) {
        return;
    }

    // Recursive case: move the top disk to the auxiliary tower
    solve_tower_of_hanoi(num_disks - 1, from_tower, aux_tower, to_tower);

    // Move the bottom disk to the destination tower
    move_disk(num_disks - 1, from_tower, to_tower);

    // Move the top disks from the auxiliary tower to the destination tower
    solve_tower_of_hanoi(num_disks - 1, aux_tower, to_tower, from_tower);
}

// Main function
int main() {
    // Initialize the towers
    for (int i = 0; i < NUM_TOWERS; i++) {
        for (int j = 0; j < 100; j++) {
            towers[i][j] = '\0';
        }
    }

    // Initialize the disks
    for (int i = 0; i < NUM_DISKS; i++) {
        disks[i] = i + 1;
    }

    // Place the disks on the first tower
    for (int i = 0; i < NUM_DISKS; i++) {
        towers[0][i] = disks[i];
    }

    // Print the initial state of the towers
    print_towers();

    // Solve the Tower of Hanoi problem
    solve_tower_of_hanoi(NUM_DISKS, 0, 2, 1);

    return 0;
}