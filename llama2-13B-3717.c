//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a cell in the grid
typedef struct {
    int state; // 0 for dead, 1 for alive
} cell_t;

// Function to print the grid
void print_grid(cell_t *grid, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (grid[i * size + j].state == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Function to update the grid
void update_grid(cell_t *grid, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            // If the cell is alive and has two or three alive neighbors, leave it alive
            if (grid[i * size + j].state == 1 && (i - 1 >= 0 && grid[i * size + j - 1].state == 1) && (i + 1 < size && grid[i * size + j + 1].state == 1)) {
                grid[i * size + j].state = 1;
            } else {
                // If the cell is alive and has less than two alive neighbors, die
                if (grid[i * size + j].state == 1 && (i - 1 >= 0 && grid[i * size + j - 1].state != 1) && (i + 1 < size && grid[i * size + j + 1].state != 1)) {
                    grid[i * size + j].state = 0;
                }
                // If the cell is dead and has exactly three alive neighbors, come to life
                else if (grid[i * size + j].state == 0 && (i - 1 >= 0 && grid[i * size + j - 1].state == 1) && (i + 1 < size && grid[i * size + j + 1].state == 1) && (j - 1 >= 0 && grid[i * size + j - 1].state == 1) && (j + 1 < size && grid[i * size + j + 1].state == 1)) {
                    grid[i * size + j].state = 1;
                }
                // Otherwise, leave the cell alone
            }
        }
    }
}

int main() {
    int size = 10; // Size of the grid
    cell_t grid[size][size]; // Grid of cells

    // Initialize the grid with random values
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            grid[i][j].state = (rand() % 2) ? 1 : 0;
        }
    }

    // Print the initial grid
    print_grid(grid, size);

    // Update the grid for 10 generations
    for (int gen = 0; gen < 10; gen++) {
        update_grid(grid, size);
    }

    // Print the final grid
    print_grid(grid, size);

    return 0;
}