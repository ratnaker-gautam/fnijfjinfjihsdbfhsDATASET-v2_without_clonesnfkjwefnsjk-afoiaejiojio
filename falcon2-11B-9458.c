//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int i, j, n;
    int grid[100][100];

    // Initialize the grid with all cells set to 0
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            grid[i][j] = 0;
        }
    }

    // Fill the grid with water
    percolate_grid(grid, n);

    // Display the final state of the grid
    printf("Final state of the grid:\n");
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            if (grid[i][j] == 1) {
                printf("W\t");
            } else {
                printf("0\t");
            }
        }
        printf("\n");
    }

    // Wait for user input
    getchar();
    return 0;
}

// Function to fill the grid with water
void percolate_grid(int grid[100][100], int n) {
    int i, j, k;
    int left[100][100], right[100][100], top[100][100], bottom[100][100];

    // Copy the grid to temporary arrays
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            left[i][j] = grid[i][j];
            right[i][j] = grid[i][j];
            top[i][j] = grid[i][j];
            bottom[i][j] = grid[i][j];
        }
    }

    // Mark the left and right boundaries of each row and column
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (i == 0) {
                left[i][j] = 1;
            }
            if (j == 0) {
                top[i][j] = 1;
            }
            if (i == n - 1) {
                right[i][j] = 1;
            }
            if (j == n - 1) {
                bottom[i][j] = 1;
            }
        }
    }

    // Check for percolation in each row and column
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            // Check for percolation in the left and right boundaries
            if (left[i][j] == 1 && right[i][j] == 1) {
                // Check for percolation in the top and bottom boundaries
                if (top[i][j] == 1 && bottom[i][j] == 1) {
                    // Fill the cell with water
                    grid[i][j] = 1;
                }
            }
        }
    }
}