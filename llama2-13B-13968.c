//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10
#define GRID_SIZE (CELL_WIDTH * CELL_HEIGHT)

// Structure to represent a cell in the grid
typedef struct cell {
    int alive;  // Whether the cell is alive or not
    int next;   // The next state of the cell (dead or alive)
} cell_t;

// Function to print the grid
void print_grid(cell_t *grid) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i * CELL_HEIGHT + j].alive) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Function to update the grid
void update_grid(cell_t *grid) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // If the cell is alive and has two or three alive neighbors, leave it alive
            if (grid[i * CELL_HEIGHT + j].alive && grid[i * CELL_HEIGHT + j - 1].alive && grid[i * CELL_HEIGHT + j + 1].alive) {
                grid[i * CELL_HEIGHT + j].next = 1;
            } else {
                // If the cell is alive and has fewer than two alive neighbors, die
                if (grid[i * CELL_HEIGHT + j].alive) {
                    grid[i * CELL_HEIGHT + j].next = 0;
                }
            }
            // If the cell is dead and has three alive neighbors, come to life
            if (!grid[i * CELL_HEIGHT + j].alive && grid[i * CELL_HEIGHT + j - 1].alive && grid[i * CELL_HEIGHT + j + 1].alive) {
                grid[i * CELL_HEIGHT + j].next = 1;
            }
        }
    }
}

int main() {
    // Create a 2D array to represent the grid
    cell_t grid[GRID_SIZE][GRID_SIZE];

    // Initialize the grid with random values
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].alive = rand() % 2;
            grid[i][j].next = grid[i][j].alive;
        }
    }

    // Print the initial grid
    print_grid(grid);

    // Update the grid for 100 generations
    for (int i = 0; i < 100; i++) {
        update_grid(grid);
    }

    // Print the final grid
    print_grid(grid);

    return 0;
}