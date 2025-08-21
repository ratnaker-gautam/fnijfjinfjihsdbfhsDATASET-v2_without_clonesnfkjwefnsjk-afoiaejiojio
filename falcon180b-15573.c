//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define P 0.5
#define TOTAL_STEPS 10000

int main() {
    int grid[HEIGHT][WIDTH];
    int i, j;
    int num_filled = 0;

    // Initialize grid with 0's
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }

    // Fill the top row with water
    for (j = 0; j < WIDTH; j++) {
        grid[0][j] = 1;
    }

    srand(time(NULL));
    int x, y;
    for (i = 1; i < TOTAL_STEPS; i++) {
        // Choose a random cell
        x = rand() % HEIGHT;
        y = rand() % WIDTH;

        // Check if the cell is empty
        if (grid[x][y] == 0) {
            // Check if the cell should be filled with water
            if (rand() % 100 < P) {
                grid[x][y] = 1;
                num_filled++;
            }
        }
    }

    printf("Grid filled with %d water cells.\n", num_filled);

    // Print the grid
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }

    return 0;
}