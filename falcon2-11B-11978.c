//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    int i, j;
    int grid[10][10];

    // Initialize the grid
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Print the initial grid
    printf("Initial grid:\n");
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            printf("%3d ", grid[i][j]);
        }
        printf("\n");
    }

    int iterations = 1000;

    for (int iteration = 0; iteration < iterations; iteration++) {
        // Update the grid
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 10; j++) {
                int neighbors = 0;

                // Count the number of live neighbors
                for (int ni = -1; ni <= 1; ni++) {
                    for (int nj = -1; nj <= 1; nj++) {
                        if (ni == 0 && nj == 0) continue;
                        if (ni == 0 && j + nj < 10) neighbors += grid[i + ni][j + nj];
                        if (ni == -1 && j + nj < 10) neighbors += grid[i + ni][j + nj];
                        if (ni == 1 && j + nj < 10) neighbors += grid[i + ni][j + nj];
                        if (nj == -1 && i + ni < 10) neighbors += grid[i + ni][j + nj];
                        if (nj == 1 && i + ni < 10) neighbors += grid[i + ni][j + nj];
                    }
                }

                // Update the cell's state
                if (grid[i][j] == 1 && (neighbors < 2 || neighbors > 3)) grid[i][j] = 0;
                if (grid[i][j] == 0 && neighbors == 3) grid[i][j] = 1;
            }
        }

        // Print the updated grid
        printf("Iteration %d:\n", iteration + 1);
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 10; j++) {
                printf("%3d ", grid[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}