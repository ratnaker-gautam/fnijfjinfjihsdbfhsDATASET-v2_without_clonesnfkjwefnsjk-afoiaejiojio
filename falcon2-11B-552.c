//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define ALIVE 1
#define DEAD 0

int main() {
    srand(time(NULL)); // Initialize random seed

    int i, j, r, c, numAlive = 0;
    int grid[ROWS][COLS] = {0}; // Initialize grid with all zeros

    printf("Let's play a curious game of life!\n");
    printf("Here's the grid:\n");

    // Print initial grid
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            printf("%2d ", grid[r][c]);
        }
        printf("\n");
    }

    // Simulate game of life
    for (i = 0; i < 100; i++) {
        printf("Generation %d:\n", i+1);

        // Update grid based on rules
        for (r = 0; r < ROWS; r++) {
            for (c = 0; c < COLS; c++) {
                numAlive = 0;

                // Count neighboring cells
                if (r > 0 && c > 0 && grid[r-1][c-1] == ALIVE) numAlive++;
                if (r > 0 && c < COLS-1 && grid[r-1][c+1] == ALIVE) numAlive++;
                if (r < ROWS-1 && c > 0 && grid[r+1][c-1] == ALIVE) numAlive++;
                if (r < ROWS-1 && c < COLS-1 && grid[r+1][c+1] == ALIVE) numAlive++;
                if (r > 0 && c > 0 && grid[r-1][c-1] == ALIVE && grid[r-1][c+1] == ALIVE) numAlive++;
                if (r > 0 && c < COLS-1 && grid[r-1][c+1] == ALIVE && grid[r+1][c+1] == ALIVE) numAlive++;
                if (r < ROWS-1 && c > 0 && grid[r+1][c-1] == ALIVE && grid[r+1][c+1] == ALIVE) numAlive++;
                if (r < ROWS-1 && c < COLS-1 && grid[r+1][c-1] == ALIVE && grid[r-1][c-1] == ALIVE) numAlive++;

                if (grid[r][c] == ALIVE && (numAlive < 2 || numAlive > 3)) grid[r][c] = DEAD;
                if (grid[r][c] == DEAD && numAlive == 3) grid[r][c] = ALIVE;
            }
        }
    }

    // Print final grid
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            printf("%2d ", grid[r][c]);
        }
        printf("\n");
    }

    return 0;
}