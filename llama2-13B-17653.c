//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to represent a grid cell
typedef struct cell {
    int alive;   // Whether the cell is alive or not
    int next;   // The next state of the cell (for the next iteration)
} cell_t;

// Function to initialize the grid with random values
void init_grid(cell_t *grid, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            grid[i * size + j].alive = (rand() % 2) == 0;
        }
    }
}

// Function to update the grid based on the current state
void update_grid(cell_t *grid, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            // If the cell is alive and has two or three alive neighbors, keep it alive
            if (grid[i * size + j].alive &&
                    grid[i * size + j].next == 1 &&
                    (grid[i * size + j - 1].alive || grid[i * size + j + 1].alive || grid[i * size + j - size].alive)) {
                grid[i * size + j].next = 1;
            } else {
                // If the cell is alive and has less than two alive neighbors, die
                if (grid[i * size + j].alive && grid[i * size + j].next == 1) {
                    grid[i * size + j].next = 0;
                }
                // If the cell is dead and has three alive neighbors, come to life
                else if (grid[i * size + j].next == 0 &&
                        grid[i * size + j - 1].alive && grid[i * size + j + 1].alive && grid[i * size + j - size].alive) {
                    grid[i * size + j].next = 1;
                }
            }
        }
    }
}

// Function to draw the grid
void draw_grid(cell_t *grid, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (grid[i * size + j].alive) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the grid with random values
    cell_t grid[100][100];
    init_grid(grid, 100);

    // Set the size of the grid
    int size = 100;

    // Set the number of iterations
    int iterations = 100;

    // Update the grid for each iteration
    for (int i = 0; i < iterations; i++) {
        update_grid(grid, size);
    }

    // Draw the final grid
    draw_grid(grid, size);

    return 0;
}