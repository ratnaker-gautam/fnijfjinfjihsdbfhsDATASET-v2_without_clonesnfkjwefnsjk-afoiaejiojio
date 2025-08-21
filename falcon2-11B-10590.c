//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define NUM_OF_SEEDS 1000
#define RANDOM_SEED (time(0))

int main() {
    // Initialize array of grid
    int grid[HEIGHT][WIDTH] = {0};

    // Place seeds in the grid
    for (int i = 0; i < NUM_OF_SEEDS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        grid[y][x] = 1;
    }

    // Perform percolation simulation
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = 0;

            // Check neighbors
            if (j > 0 && grid[i][j - 1]) {
                neighbors++;
            }
            if (j < WIDTH - 1 && grid[i][j + 1]) {
                neighbors++;
            }
            if (i > 0 && grid[i - 1][j]) {
                neighbors++;
            }
            if (i < HEIGHT - 1 && grid[i + 1][j]) {
                neighbors++;
            }

            // Update grid
            if (grid[i][j] && neighbors == 0) {
                grid[i][j] = 0;
            } else if (!grid[i][j] && neighbors >= 4) {
                grid[i][j] = 1;
            }
        }
    }

    // Print grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j]) {
                printf("x");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }

    return 0;
}