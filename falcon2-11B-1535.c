//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int gridSize = 20;
    int numNeighbors = 8;
    int numIterations = 100;

    int grid[gridSize][gridSize];
    int *percolatedCells = (int *)malloc(gridSize * gridSize * sizeof(int));

    for (int i = 0; i < gridSize; i++) {
        for (int j = 0; j < gridSize; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    srand(time(NULL));

    for (int i = 0; i < numIterations; i++) {
        for (int j = 0; j < gridSize; j++) {
            for (int k = 0; k < gridSize; k++) {
                int numOpenNeighbors = 0;

                if (j > 0) {
                    if (grid[j - 1][k] == 1) {
                        numOpenNeighbors++;
                    }
                }
                if (j < gridSize - 1) {
                    if (grid[j + 1][k] == 1) {
                        numOpenNeighbors++;
                    }
                }
                if (k > 0) {
                    if (grid[j][k - 1] == 1) {
                        numOpenNeighbors++;
                    }
                }
                if (k < gridSize - 1) {
                    if (grid[j][k + 1] == 1) {
                        numOpenNeighbors++;
                    }
                }

                if (grid[j][k] == 1 && numOpenNeighbors >= numNeighbors) {
                    percolatedCells[i * gridSize * gridSize + j * gridSize + k] = 1;
                }
            }
        }
    }

    int totalPercolatedCells = 0;
    for (int i = 0; i < gridSize * gridSize; i++) {
        if (percolatedCells[i] == 1) {
            totalPercolatedCells++;
        }
    }

    printf("Total percolated cells: %d\n", totalPercolatedCells);

    free(percolatedCells);

    return 0;
}