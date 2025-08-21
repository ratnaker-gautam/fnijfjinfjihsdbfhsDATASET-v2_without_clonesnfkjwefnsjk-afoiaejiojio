//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: futuristic
/*
 * Percolation Simulator
 *
 * Written by [Your Name] in [Year]
 *
 * This program simulates the percolation of water through a grid of
 * connected cells. The cells are arranged in a rectangular grid, and
 * the water flows through the grid by moving from one cell to the
 * next.
 *
 * The program uses a 2D array to represent the grid, where each
 * element of the array represents a cell in the grid. The program
 * uses a random number generator to determine which cells are
 * percolated and which are not.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define P 0.5

int grid[N][N];

int main() {
    // Initialize the grid with random values
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Print the initial state of the grid
    printf("Initial state of the grid:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Simulate the percolation of water through the grid
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                // Check if the cell is percolated
                if (rand() / (double)RAND_MAX < P) {
                    // If the cell is percolated, set it to 2
                    grid[i][j] = 2;
                }
            }
        }
    }

    // Print the final state of the grid
    printf("Final state of the grid:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}