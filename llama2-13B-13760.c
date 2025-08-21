//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// Define the grid structure
typedef struct {
    int alive;
    int next;
} grid_t;

// Define the game's state as a 2D array of grid_t structures
grid_t grid[WIDTH][HEIGHT];

// Define the game's rules:
// 1. If a cell is alive and has two or three alive neighbors, it stays alive in the next generation.
// 2. If a cell is alive and has fewer than two alive neighbors, it dies (underpopulation).
// 3. If a cell is alive and has more than three alive neighbors, it dies (overpopulation).

void update_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Calculate the number of alive neighbors
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) continue; // Don't count the current cell
                    if (grid[i + k][j + l].alive) alive_neighbors++;
                }
            }

            // Apply the game's rules
            if (grid[i][j].alive && alive_neighbors >= 2 && alive_neighbors <= 3) {
                grid[i][j].next = 1; // Stay alive
            } else if (grid[i][j].alive && alive_neighbors < 2) {
                grid[i][j].next = 0; // Die of underpopulation
            } else if (grid[i][j].alive && alive_neighbors > 3) {
                grid[i][j].next = 0; // Die of overpopulation
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Initialize randomness

    // Initialize the grid with random values
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].alive = (rand() % 2) ? 1 : 0; // 50% chance of starting alive
            grid[i][j].next = 0; // Initialize all cells as dead for the first generation
        }
    }

    // Run the game for 100 generations
    for (int i = 0; i < 100; i++) {
        update_grid();
    }

    // Print the final state of the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j].alive) {
                printf("Alive cell at (%d, %d)\n", i, j);
            } else {
                printf("Dead cell at (%d, %d)\n", i, j);
            }
        }
    }

    return 0;
}