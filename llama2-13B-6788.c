//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define CELL_SIZE 5

// Retro-style game of life rules
void update_cells(int *grid, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            // Count the number of alive neighbors
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0) continue;
                    if (grid[i + k * CELL_SIZE + j * CELL_SIZE] == 1) {
                        alive_neighbors++;
                    }
                }
            }

            // Apply the rules
            if (alive_neighbors < 2 && alive_neighbors > 0) {
                grid[i * CELL_SIZE + j] = 0; // die
            } else if (alive_neighbors == 2 || alive_neighbors == 3) {
                grid[i * CELL_SIZE + j] = 1; // survive
            } else {
                grid[i * CELL_SIZE + j] = 0; // die
            }
        }
    }
}

int main() {
    int grid[WIDTH * HEIGHT];
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        grid[i] = (rand() % 2) ? 1 : 0; // initialize with random alive cells
    }

    // Game loop
    for (int generation = 0; generation < 100; generation++) {
        update_cells(grid, WIDTH * HEIGHT);
        printf("Generation %d\n", generation + 1);

        // Print the current state of the grid
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (grid[i * HEIGHT + j] == 1) {
                    printf("*");
                } else {
                    printf(".");
                }
            }
            printf("\n");
        }
    }

    return 0;
}