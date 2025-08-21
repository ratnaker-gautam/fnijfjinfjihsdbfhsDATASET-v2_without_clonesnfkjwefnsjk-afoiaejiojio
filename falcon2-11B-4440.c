//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Generate a grid of cells
    int grid[100][100];
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            grid[i][j] = 0; // Initialize all cells to be empty
        }
    }

    // Simulate the percolation process
    srand(time(NULL)); // Seed the random number generator
    int num_filled_cells = 0;
    for (int step = 0; step < 10000; step++) {
        // Select a random cell in the grid
        int x = rand() % 100;
        int y = rand() % 100;

        // Check if the cell is empty
        if (grid[x][y] == 0) {
            // Fill the cell with water
            grid[x][y] = 1;

            // Check if the cell is connected to any other filled cells
            int num_neighbors = 0;
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (i == 0 && j == 0) {
                        continue;
                    }
                    if (i!= 0 || j!= 0) {
                        int nx = x + i;
                        int ny = y + j;
                        if (nx >= 0 && nx < 100 && ny >= 0 && ny < 100) {
                            if (grid[nx][ny] == 1) {
                                num_neighbors++;
                            }
                        }
                    }
                }
            }

            // If the cell is connected to at least one other filled cell, it percolates
            if (num_neighbors >= 1) {
                num_filled_cells++;
            }
        }
    }

    // Output the final result
    printf("Number of filled cells: %d\n", num_filled_cells);

    return 0;
}