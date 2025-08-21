//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[])
{
    // Initialize the grid with random initial state
    int grid[50][50] = {0};
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Print the initial grid state
    printf("The grid before the Game of Life:\n");
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Play the Game of Life
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            // Check the current state of the cell and its neighbors
            int neighbors = 0;
            if (i > 0) {
                neighbors += grid[i-1][j];
            }
            if (i < 49) {
                neighbors += grid[i+1][j];
            }
            if (j > 0) {
                neighbors += grid[i][j-1];
            }
            if (j < 49) {
                neighbors += grid[i][j+1];
            }

            // Apply the Game of Life rules
            if (grid[i][j] == 1 && (neighbors == 2 || neighbors == 3)) {
                grid[i][j] = 1;
            } else if (grid[i][j] == 0 && neighbors == 3) {
                grid[i][j] = 1;
            }
        }
    }

    // Print the final grid state
    printf("The grid after the Game of Life:\n");
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}