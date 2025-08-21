//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CELL_SIZE 10
#define GRID_SIZE (CELL_SIZE * CELL_SIZE)

typedef struct {
    int state;   // 0 for dead, 1 for alive
    int neighbors; // number of alive neighbors
} cell_t;

cell_t grid[GRID_SIZE]; // 2D array to store the game grid

// Function to print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i * GRID_SIZE + j].state);
        }
        printf("\n");
    }
}

// Function to update the grid
void update_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // If the cell is alive and has 2 or 3 alive neighbors, leave it alive
            if (grid[i * GRID_SIZE + j].state == 1 &&
                    (grid[i * GRID_SIZE + j - 1].state == 1 && grid[i * GRID_SIZE + j + 1].state == 1) ||
                    (grid[i * GRID_SIZE + j - CELL_SIZE].state == 1 && grid[i * GRID_SIZE + j + CELL_SIZE].state == 1)) {
                grid[i * GRID_SIZE + j].state = 1;
            }
            // If the cell is dead and has 3 alive neighbors, bring it to life
            else if (grid[i * GRID_SIZE + j].state == 0 &&
                    (grid[i * GRID_SIZE + j - 1].state == 1 && grid[i * GRID_SIZE + j + 1].state == 1 &&
                     grid[i * GRID_SIZE + j - CELL_SIZE].state == 1 && grid[i * GRID_SIZE + j + CELL_SIZE].state == 1)) {
                grid[i * GRID_SIZE + j].state = 1;
            }
            // Otherwise, leave the cell dead
            else {
                grid[i * GRID_SIZE + j].state = 0;
            }
        }
    }
}

int main() {
    // Initialize the grid with random values
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i * GRID_SIZE + j].state = (rand() % 2) ? 1 : 0;
        }
    }

    // Print the initial grid
    print_grid();

    // Update the grid 10 times
    for (int i = 0; i < 10; i++) {
        update_grid();
    }

    // Print the final grid
    print_grid();

    return 0;
}