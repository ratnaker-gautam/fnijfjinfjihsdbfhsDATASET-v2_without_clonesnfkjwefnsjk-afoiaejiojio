//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

// Structure to represent a Hanoi Tower
typedef struct {
    int num_rings;
    int peg_a[100];
    int peg_b[100];
    int peg_c[100];
} HanoiTower;

// Function to initialize a Hanoi Tower
void initialize_hanoi_tower(HanoiTower *tower, int num_rings) {
    // Set the number of rings
    tower->num_rings = num_rings;

    // Initialize the pegs
    for (int i = 0; i < num_rings; i++) {
        tower->peg_a[i] = num_rings - i;
        tower->peg_b[i] = 0;
        tower->peg_c[i] = 0;
    }
}

// Function to move a ring from one peg to another
void move_ring(HanoiTower *tower, int from_peg, int to_peg) {
    // Get the ring to be moved
    int ring = tower->peg_a[from_peg];

    // Move the ring
    tower->peg_a[from_peg] = 0;
    tower->peg_b[to_peg] = ring;

    // Print the move
    printf("Move ring %d from peg %d to peg %d\n", ring, from_peg + 1, to_peg + 1);
}

// Function to solve the Hanoi Tower problem
void solve_hanoi_tower(HanoiTower *tower, int from_peg, int to_peg, int num_rings) {
    // Check if the base case has been reached
    if (num_rings == 0) {
        return;
    }

    // Move the top num_rings-1 rings to the other peg
    solve_hanoi_tower(tower, from_peg, to_peg, num_rings - 1);

    // Move the remaining ring to the peg
    move_ring(tower, from_peg, to_peg);

    // Move the num_rings-1 rings back to the original peg
    solve_hanoi_tower(tower, to_peg, from_peg, num_rings - 1);
}

// Main function
int main() {
    // Create the Hanoi Tower
    HanoiTower tower;
    initialize_hanoi_tower(&tower, 8);

    // Solve the Hanoi Tower problem
    solve_hanoi_tower(&tower, 0, 1, 8);

    return 0;
}