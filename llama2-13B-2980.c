//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100

// Structure to represent a cell in the grid
typedef struct {
    int alive;  // Whether the cell is alive or not
    int generation;  // The generation of the cell
} cell_t;

// Function to initialize the grid with random values
void init_grid(cell_t *grid) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            grid[i * GRID_SIZE + j].alive = rand() % 2;
            grid[i * GRID_SIZE + j].generation = 0;
        }
    }
}

// Function to update the grid based on the current generation
void update_grid(cell_t *grid) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            // If the cell is alive and has two or three alive neighbors, leave it alive
            if (grid[i * GRID_SIZE + j].alive && (grid[i * GRID_SIZE + j - 1].alive + grid[i * GRID_SIZE + j + 1].alive + grid[i * GRID_SIZE + j - GRID_SIZE].alive) >= 2) {
                grid[i * GRID_SIZE + j].alive = 1;
            }
            // If the cell is dead and has exactly three alive neighbors, bring it to life
            else if (!grid[i * GRID_SIZE + j].alive && (grid[i * GRID_SIZE + j - 1].alive + grid[i * GRID_SIZE + j + 1].alive + grid[i * GRID_SIZE + j - GRID_SIZE].alive) == 3) {
                grid[i * GRID_SIZE + j].alive = 1;
            }
            // If the cell is alive and has less than two alive neighbors, kill it
            else if (grid[i * GRID_SIZE + j].alive && (grid[i * GRID_SIZE + j - 1].alive + grid[i * GRID_SIZE + j + 1].alive) < 2) {
                grid[i * GRID_SIZE + j].alive = 0;
            }
            // If the cell is dead and has more than three alive neighbors, bring it to life
            else if (!grid[i * GRID_SIZE + j].alive && (grid[i * GRID_SIZE + j - 1].alive + grid[i * GRID_SIZE + j + 1].alive + grid[i * GRID_SIZE + j - GRID_SIZE].alive) > 3) {
                grid[i * GRID_SIZE + j].alive = 1;
            }
            // Otherwise, leave the cell alone
        }
    }
}

// Function to print the grid
void print_grid(cell_t *grid) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (grid[i * GRID_SIZE + j].alive) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    // Initialize the grid
    cell_t grid[GRID_SIZE][GRID_SIZE];
    init_grid(grid);

    // Run the simulation for 100 generations
    for (int i = 0; i < 100; i++) {
        update_grid(grid);
    }

    // Print the final grid
    print_grid(grid);

    return 0;
}