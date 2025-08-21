//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: thoughtful
// Libraries
#include <stdio.h>
#include <stdlib.h>

// Constants
#define NUM_TOWERS 3  // Number of towers
#define NUM_DISKS 8   // Number of disks

// Function prototypes
void hanoi(int n, int from, int to, int via);
void print_towers(int towers[NUM_TOWERS][NUM_DISKS]);

// Main function
int main() {
    // Initialize the towers
    int towers[NUM_TOWERS][NUM_DISKS];
    for (int i = 0; i < NUM_TOWERS; i++) {
        for (int j = 0; j < NUM_DISKS; j++) {
            towers[i][j] = 0;
        }
    }

    // Set the initial configuration of the towers
    for (int i = 0; i < NUM_DISKS; i++) {
        towers[0][i] = i + 1;
    }

    // Solve the puzzle
    hanoi(NUM_DISKS, 0, 2, 1);

    // Print the final configuration of the towers
    print_towers(towers);

    return 0;
}

// Hanoi function
void hanoi(int n, int from, int to, int via) {
    // Base case
    if (n == 1) {
        printf("Move disk %d from tower %d to tower %d\n", n, from + 1, to + 1);
        return;
    }

    // Recursive case
    hanoi(n - 1, from, via, to);
    printf("Move disk %d from tower %d to tower %d\n", n, from + 1, to + 1);
    hanoi(n - 1, via, to, from);
}

// Print towers function
void print_towers(int towers[NUM_TOWERS][NUM_DISKS]) {
    for (int i = 0; i < NUM_DISKS; i++) {
        printf("%d\t%d\t%d\n", towers[0][i], towers[1][i], towers[2][i]);
    }
}