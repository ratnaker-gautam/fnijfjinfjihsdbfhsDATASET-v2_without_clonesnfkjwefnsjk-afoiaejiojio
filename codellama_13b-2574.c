//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: careful
/*
 * Game of Life
 *
 * Uses the following cells:
 *   - 0: dead cell
 *   - 1: live cell
 *
 * Rules:
 *   - If a live cell has 2 or 3 live neighbors, it stays alive.
 *   - If a live cell has less than 2 live neighbors, it dies (underpopulation).
 *   - If a live cell has more than 3 live neighbors, it dies (overpopulation).
 *   - If a dead cell has exactly 3 live neighbors, it becomes a live cell (reproduction).
 *
 * Implementation:
 *   - The game is implemented as a 2D array, with each element representing a cell.
 *   - The array is initialized with a random pattern of live and dead cells.
 *   - The game is played by iterating over the array, applying the rules to each cell.
 *   - The game ends when the pattern reaches a stable state.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define CELLS (WIDTH * HEIGHT)
#define ALIVE 1
#define DEAD 0

int main() {
    int grid[WIDTH][HEIGHT];

    // Initialize random pattern
    srand(time(NULL));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Play game
    int generations = 0;
    while (1) {
        generations++;

        // Apply rules
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                int neighbors = 0;
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (i + k >= 0 && i + k < WIDTH && j + l >= 0 && j + l < HEIGHT) {
                            neighbors += grid[i + k][j + l];
                        }
                    }
                }

                if (grid[i][j] == ALIVE) {
                    if (neighbors < 2 || neighbors > 3) {
                        grid[i][j] = DEAD;
                    }
                } else {
                    if (neighbors == 3) {
                        grid[i][j] = ALIVE;
                    }
                }
            }
        }

        // Print grid
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
        printf("\n");

        // Check for stable state
        int stable = 1;
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (grid[i][j] != grid[i][j + 1] || grid[i][j] != grid[i + 1][j]) {
                    stable = 0;
                    break;
                }
            }
        }
        if (stable) {
            break;
        }
    }

    // Print final state
    printf("Final state after %d generations:\n", generations);
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    return 0;
}