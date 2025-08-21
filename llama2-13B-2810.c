//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// Structure to represent a cell in the game of life
typedef struct cell {
    int alive;  // Whether the cell is alive or not
    int neighbors_alive;  // Number of alive neighbors
} cell_t;

// Function to initialize the grid with random values
void init_grid(cell_t* grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i * HEIGHT + j].alive = (rand() % 2) == 0;
            grid[i * HEIGHT + j].neighbors_alive = 0;
        }
    }
}

// Function to iterate through the grid and apply the game of life rules
void apply_rules(cell_t* grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // Count the number of alive neighbors
            int neighbors_alive = 0;
            if (i - 1 >= 0 && grid[i - 1 * HEIGHT + j].alive) {
                neighbors_alive++;
            }
            if (i + 1 < WIDTH && grid[i + 1 * HEIGHT + j].alive) {
                neighbors_alive++;
            }
            if (j - 1 >= 0 && grid[i * HEIGHT + j - 1].alive) {
                neighbors_alive++;
            }
            if (j + 1 < HEIGHT && grid[i * HEIGHT + j + 1].alive) {
                neighbors_alive++;
            }

            // Apply the rules based on the number of alive neighbors
            if (grid[i * HEIGHT + j].alive && neighbors_alive >= 2 && neighbors_alive <= 3) {
                grid[i * HEIGHT + j].alive = 1;  // alive cell stays alive
            } else if (!grid[i * HEIGHT + j].alive && neighbors_alive == 3) {
                grid[i * HEIGHT + j].alive = 1;  // dead cell becomes alive
            } else {
                grid[i * HEIGHT + j].alive = 0;  // all other cells die
            }
        }
    }
}

// Main function
int main() {
    cell_t grid[WIDTH * HEIGHT];  // Grid to store the cells
    init_grid(grid);

    int generations = 100;  // Number of generations to run the game for
    int i;

    for (i = 0; i < generations; i++) {
        apply_rules(grid);
    }

    return 0;
}