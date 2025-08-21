//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

int main() {
    int grid[8][8];
    int aliveCells = 0;

    // Fill the grid with random live cells
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = 1;
                aliveCells++;
            } else {
                grid[i][j] = 0;
            }
        }
    }

    // Print the initial grid
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Run the game of life
    int nextGrid[8][8];
    while (aliveCells!= 0) {
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                int liveNeighbors = 0;
                for (int x = -1; x <= 1; x++) {
                    for (int y = -1; y <= 1; y++) {
                        if (x == 0 && y == 0) {
                            continue;
                        }
                        int neighborRow = i + x;
                        int neighborCol = j + y;
                        if (neighborRow >= 0 && neighborRow < 8 && neighborCol >= 0 && neighborCol < 8) {
                            liveNeighbors += grid[neighborRow][neighborCol];
                        }
                    }
                }
                if (grid[i][j] == 1 && liveNeighbors == 2 || grid[i][j] == 0 && liveNeighbors == 3) {
                    nextGrid[i][j] = 1;
                } else {
                    nextGrid[i][j] = 0;
                }
            }
        }
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                grid[i][j] = nextGrid[i][j];
            }
        }
        aliveCells = 0;
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (grid[i][j] == 1) {
                    aliveCells++;
                }
            }
        }
    }

    // Print the final grid
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}