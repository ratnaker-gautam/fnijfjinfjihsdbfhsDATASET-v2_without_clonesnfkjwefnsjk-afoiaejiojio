//GEMINI-pro DATASET v1.0 Category: Game ; Style: Claude Shannon
// Shannon-inspired Game of Life by Claude Shannon

#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 24

// Grid of cells
int grid[HEIGHT][WIDTH];

// Rules:
// 1. Any cell with fewer than two or more than three live neighbors dies.
// 2. Any dead cell with exactly three live neighbors becomes alive.
// 3. All other cells remain in their current state.

int main() {
    // Initialize the grid with random values
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Create a copy of the grid for the next generation
    int nextGrid[HEIGHT][WIDTH];

    // Main game loop
    while (1) {
        // Calculate the number of live neighbors for each cell
        int neighbors[HEIGHT][WIDTH];
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                neighbors[i][j] = 0;
                for (int di = -1; di <= 1; di++) {
                    for (int dj = -1; dj <= 1; dj++) {
                        if (i + di >= 0 && i + di < HEIGHT && j + dj >= 0 && j + dj < WIDTH && (di != 0 || dj != 0)) {
                            neighbors[i][j] += grid[i + di][j + dj];
                        }
                    }
                }
            }
        }

        // Apply the rules to each cell
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (grid[i][j] == 1) {
                    if (neighbors[i][j] < 2 || neighbors[i][j] > 3) {
                        nextGrid[i][j] = 0;
                    } else {
                        nextGrid[i][j] = 1;
                    }
                } else {
                    if (neighbors[i][j] == 3) {
                        nextGrid[i][j] = 1;
                    } else {
                        nextGrid[i][j] = 0;
                    }
                }
            }
        }

        // Copy the next generation grid to the current generation grid
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                grid[i][j] = nextGrid[i][j];
            }
        }

        // Print the grid
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (grid[i][j] == 1) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}