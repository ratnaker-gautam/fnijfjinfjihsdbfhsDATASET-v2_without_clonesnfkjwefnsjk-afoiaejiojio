//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    // Initialize random seed for reproducibility
    srand(time(NULL));

    // Set up grid
    int grid[3][3] = {
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };

    // Start the simulation
    for (int i = 0; i < 30; i++) {
        // Check neighbors for each cell
        for (int j = 0; j < 3; j++) {
            for (int k = 0; k < 3; k++) {
                int neighbors = 0;
                int x = j - 1;
                int y = k - 1;
                if (x >= 0 && y >= 0) {
                    neighbors += grid[x][y];
                }
                x = j;
                y = k - 1;
                if (x < 2 && y >= 0) {
                    neighbors += grid[x][y];
                }
                x = j - 1;
                y = k;
                if (x >= 0 && y < 2) {
                    neighbors += grid[x][y];
                }
                x = j;
                y = k;
                if (x < 2 && y < 2) {
                    neighbors += grid[x][y];
                }

                if (neighbors == 3 || neighbors == 2) {
                    grid[j][k] = 1;
                } else if (neighbors < 2) {
                    grid[j][k] = 0;
                }
            }
        }
    }

    // Print the grid
    for (int j = 0; j < 3; j++) {
        for (int k = 0; k < 3; k++) {
            printf("%d ", grid[j][k]);
        }
        printf("\n");
    }

    return 0;
}