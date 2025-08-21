//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>

// Define the grid size
#define GRID_SIZE 10

// Define the number of cells in the grid
#define CELL_COUNT (GRID_SIZE * GRID_SIZE)

// Define the alive and dead states
typedef enum { ALIVE, DEAD } cell_state;

// Define the grid structure
struct grid {
    cell_state cells[CELL_COUNT];
};

// Define the game of life rules
void apply_rules(struct grid *grid) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Check the current cell's state
            cell_state current_state = grid->cells[i * GRID_SIZE + j];

            // If the cell is alive and has two or three alive neighbors, leave it alive
            if (current_state == ALIVE &&
                    (grid->cells[(i + 1) * GRID_SIZE + j] == ALIVE &&
                     grid->cells[i * GRID_SIZE + (j + 1)] == ALIVE &&
                     grid->cells[i * GRID_SIZE + (j - 1)] == ALIVE)) {
                grid->cells[i * GRID_SIZE + j] = ALIVE;
            }

            // If the cell is dead and has exactly three alive neighbors, bring it to life
            else if (current_state == DEAD &&
                     grid->cells[(i + 1) * GRID_SIZE + j] == ALIVE &&
                     grid->cells[i * GRID_SIZE + (j + 1)] == ALIVE &&
                     grid->cells[i * GRID_SIZE + (j - 1)] == ALIVE) {
                grid->cells[i * GRID_SIZE + j] = ALIVE;
            }

            // If the cell is alive and has fewer than two alive neighbors, kill it
            else if (current_state == ALIVE &&
                     !(grid->cells[(i + 1) * GRID_SIZE + j] == ALIVE &&
                       grid->cells[i * GRID_SIZE + (j + 1)] == ALIVE &&
                       grid->cells[i * GRID_SIZE + (j - 1)] == ALIVE)) {
                grid->cells[i * GRID_SIZE + j] = DEAD;
            }

            // If the cell is dead and has more than three alive neighbors, bring it to life
            else if (current_state == DEAD &&
                     grid->cells[(i + 1) * GRID_SIZE + j] == ALIVE &&
                     grid->cells[i * GRID_SIZE + (j + 1)] == ALIVE &&
                     grid->cells[i * GRID_SIZE + (j - 1)] == ALIVE &&
                     grid->cells[i * GRID_SIZE + (j + 2)] == ALIVE &&
                     grid->cells[i * GRID_SIZE + (j - 2)] == ALIVE) {
                grid->cells[i * GRID_SIZE + j] = ALIVE;
            }
        }
    }
}

int main() {
    struct grid grid;

    // Initialize the grid with random alive and dead cells
    for (int i = 0; i < CELL_COUNT; i++) {
        grid.cells[i] = (i % 2) ? ALIVE : DEAD;
    }

    // Apply the game of life rules for 10 generations
    for (int gen = 0; gen < 10; gen++) {
        apply_rules(&grid);
    }

    // Print the final state of the grid
    for (int i = 0; i < CELL_COUNT; i++) {
        if (grid.cells[i] == ALIVE) {
            printf("1");
        } else {
            printf("0");
        }
    }

    return 0;
}