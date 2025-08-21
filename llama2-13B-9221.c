//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

// Define the grid size
#define GRID_SIZE 100

// Define the number of generations
#define GENERATIONS 100

// Define the initial population
int init_population[GRID_SIZE][GRID_SIZE] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 0, 1, 1, 1, 1, 1, 1},
    {1, 1, 0, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 0, 0, 1, 1, 1, 1, 1, 1},
    {1, 1, 0, 0, 0, 1, 1, 1, 1, 1},
    {1, 1, 0, 0, 0, 0, 1, 1, 1, 1},
    {1, 1, 0, 0, 0, 0, 0, 1, 1, 1},
    {1, 1, 0, 0, 0, 0, 0, 0, 1, 1},
    {1, 1, 0, 0, 0, 0, 0, 0, 0, 1}
};

// Define the grid structure
typedef struct {
    int alive;
    int x;
    int y;
} cell_t;

// Define the grid array
cell_t grid[GRID_SIZE][GRID_SIZE];

// Define the number of alive cells
int alive_cells = 0;

// Define the number of dead cells
int dead_cells = 0;

// Define the next generation function
void next_generation() {
    // Iterate over the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Check if the cell is alive
            if (grid[i][j].alive) {
                // Calculate the neighbors
                int neighbors = count_neighbors(i, j);
                // Check if the cell is alive and has two or three alive neighbors
                if (neighbors == 2 || neighbors == 3) {
                    // Keep the cell alive in the next generation
                    grid[i][j].alive = 1;
                    alive_cells++;
                } else {
                    // If the cell is dead and has three alive neighbors, bring it back to life
                    if (neighbors == 3) {
                        grid[i][j].alive = 1;
                        alive_cells++;
                    }
                }
            }
        }
    }
}

// Define the count neighbors function
int count_neighbors(int i, int j) {
    int neighbors = 0;
    // Check the top-left cell
    if (i > 0 && grid[i - 1][j].alive) {
        neighbors++;
    }
    // Check the top cell
    if (i > 0 && grid[i - 1][j + 1].alive) {
        neighbors++;
    }
    // Check the top-right cell
    if (i > 0 && grid[i - 1][j - 1].alive) {
        neighbors++;
    }
    // Check the left cell
    if (j > 0 && grid[i][j - 1].alive) {
        neighbors++;
    }
    // Check the right cell
    if (j < GRID_SIZE - 1 && grid[i][j + 1].alive) {
        neighbors++;
    }
    // Check the bottom-left cell
    if (i < GRID_SIZE - 1 && grid[i + 1][j].alive) {
        neighbors++;
    }
    // Check the bottom cell
    if (i < GRID_SIZE - 1 && grid[i + 1][j + 1].alive) {
        neighbors++;
    }
    // Check the bottom-right cell
    if (i < GRID_SIZE - 1 && grid[i + 1][j - 1].alive) {
        neighbors++;
    }
    return neighbors;
}

int main() {
    // Initialize the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].alive = init_population[i][j];
        }
    }

    // Run the game of life for GENERATIONS generations
    for (int g = 0; g < GENERATIONS; g++) {
        next_generation();
    }

    // Print the final state of the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].alive) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }

    return 0;
}