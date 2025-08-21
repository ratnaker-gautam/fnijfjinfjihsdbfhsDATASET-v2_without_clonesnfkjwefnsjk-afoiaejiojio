//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

// Define the grid size
#define GRID_SIZE 100

// Define the number of generations
#define GENERATIONS 10

// Define the initial population
int initPopulation[GRID_SIZE][GRID_SIZE] = {
    // Top row
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    // Middle row
    {1, 1, 1, 0, 1, 1, 1, 1, 1, 1},
    // Bottom row
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Define the rules for the game of life
void updateGrid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Check for alive neighbors
            int aliveNeighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0) continue;
                    if (grid[i + k][j + l] == 1) aliveNeighbors++;
                }
            }
            
            // Apply the rules
            if (grid[i][j] == 1 && aliveNeighbors == 2) {
                grid[i][j] = 1; // alive
            } else if (grid[i][j] == 1 && aliveNeighbors < 2) {
                grid[i][j] = 0; // dead
            } else if (grid[i][j] == 0 && aliveNeighbors == 3) {
                grid[i][j] = 1; // alive
            } else {
                grid[i][j] = 0; // dead
            }
        }
    }
}

int main() {
    // Create the grid
    int grid[GRID_SIZE][GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = initPopulation[i][j];
        }
    }

    // Run the game of life for GENERATIONS generations
    for (int i = 0; i < GENERATIONS; i++) {
        updateGrid(grid);
    }

    // Print the final grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}