//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define ROWS 100
#define COLS 100

int main() {
    int i, j, n, liveNeighbors;

    // Initialize the grid with random living cells
    int grid[ROWS][COLS] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    // Print the initial grid
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j]) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    // Implement the rules of Conway's Game of Life
    while (1) {
        // Count the number of live neighbors for each cell
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                liveNeighbors = 0;
                if (i > 0 && grid[i - 1][j]) {
                    liveNeighbors++;
                }
                if (i < ROWS - 1 && grid[i + 1][j]) {
                    liveNeighbors++;
                }
                if (j > 0 && grid[i][j - 1]) {
                    liveNeighbors++;
                }
                if (j < COLS - 1 && grid[i][j + 1]) {
                    liveNeighbors++;
                }

                // Update the grid based on the number of live neighbors
                if (grid[i][j]) {
                    if (liveNeighbors < 2 || liveNeighbors > 3) {
                        grid[i][j] = 0;
                    }
                } else {
                    if (liveNeighbors == 3) {
                        grid[i][j] = 1;
                    }
                }
            }
        }

        // Print the updated grid
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (grid[i][j]) {
                    printf("X");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
    }

    return 0;
}