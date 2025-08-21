//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Grid size
#define N 10

// Probability of a cell being open
#define P 0.5

// Main function
int main() {
    // Initialize the grid
    uint8_t grid[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = (rand() < (RAND_MAX * P)) ? 1 : 0;
        }
    }

    // Print the grid
    printf("Initial grid:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Perform the percolation simulation
    int num_open_cells = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                // Check if the cell is connected to the top of the grid
                if (i == 0 || grid[i-1][j] == 1) {
                    num_open_cells++;
                    // Recursively check all adjacent cells
                    dfs(grid, i, j);
                }
            }
        }
    }

    // Print the number of open cells
    printf("Number of open cells: %d\n", num_open_cells);

    return 0;
}

// Depth-first search function
void dfs(uint8_t grid[][N], int i, int j) {
    // Check if the cell is out of bounds or already visited
    if (i < 0 || i >= N || j < 0 || j >= N || grid[i][j] == 0) {
        return;
    }

    // Mark the cell as visited
    grid[i][j] = 0;

    // Recursively check all adjacent cells
    dfs(grid, i-1, j);
    dfs(grid, i+1, j);
    dfs(grid, i, j-1);
    dfs(grid, i, j+1);
}