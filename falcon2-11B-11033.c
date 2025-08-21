//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

int main() {
    int grid[8][8];
    int alive_count = 0;

    // Initialize the grid with random alive cells
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Print the initial grid
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%d", grid[i][j]);
        }
        printf("\n");
    }

    // Simulate the next generation of cells
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            int neighbors = 0;

            // Count the number of live neighbors
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    int x = i + k;
                    int y = j + l;

                    if (x >= 0 && x < 8 && y >= 0 && y < 8) {
                        neighbors += grid[x][y];
                    }
                }
            }

            if (grid[i][j] && (neighbors < 2 || neighbors > 3)) {
                grid[i][j] = 0;
            } else if (!grid[i][j] && neighbors == 3) {
                grid[i][j] = 1;
                alive_count++;
            }
        }
    }

    // Print the next generation of cells
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%d", grid[i][j]);
        }
        printf("\n");
    }

    // Print the number of alive cells
    printf("Number of alive cells: %d\n", alive_count);

    return 0;
}