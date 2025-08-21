//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

int main() {
    int grid[HEIGHT][WIDTH];
    int nextGrid[HEIGHT][WIDTH];

    // Initialize the grid with random values
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Main game loop
    while (1) {
        // Calculate the next state of the grid
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                int neighbors = 0;

                // Count the number of living neighbors
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH && (k != 0 || l != 0)) {
                            neighbors += grid[i + k][j + l];
                        }
                    }
                }

                // Apply the rules of the Game of Life
                if (grid[i][j] == 1) {
                    if (neighbors < 2 || neighbors > 3) {
                        nextGrid[i][j] = 0;
                    } else {
                        nextGrid[i][j] = 1;
                    }
                } else {
                    if (neighbors == 3) {
                        nextGrid[i][j] = 1;
                    } else {
                        nextGrid[i][j] = 0;
                    }
                }
            }
        }

        // Update the grid with the new state
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                grid[i][j] = nextGrid[i][j];
            }
        }

        // Print the grid to the console
        printf("\033[2J\033[H");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%s", grid[i][j] ? "█" : " ");
            }
            printf("\n");
        }

        // Sleep for a bit to slow down the simulation
        usleep(100000);
    }

    return 0;
}