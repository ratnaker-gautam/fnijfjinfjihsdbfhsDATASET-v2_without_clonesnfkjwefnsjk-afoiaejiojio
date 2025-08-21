//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int grid[100][100];
    int numOpen = 0;

    // Create a 2D grid of cells
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            grid[i][j] = 0;
        }
    }

    // Randomly open some nodes
    srand(time(0));
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            if (rand() % 100 < 50) {
                grid[i][j] = 1;
                numOpen++;
            }
        }
    }

    // Check if any node is open in the connected region
    int openRegion = 0;
    while (openRegion < numOpen) {
        int openNodes = 0;
        for (int i = 0; i < 100; i++) {
            for (int j = 0; j < 100; j++) {
                if (grid[i][j] == 1) {
                    openNodes++;
                }
            }
        }

        if (openNodes == 0) {
            break;
        }

        openRegion++;

        for (int i = 0; i < 100; i++) {
            for (int j = 0; j < 100; j++) {
                if (grid[i][j] == 0) {
                    if ((i > 0 && grid[i - 1][j] == 1) ||
                        (j > 0 && grid[i][j - 1] == 1) ||
                        (i > 0 && j > 0 && grid[i - 1][j - 1] == 1)) {
                        grid[i][j] = 1;
                        numOpen++;
                    }
                }
            }
        }
    }

    // Output the final state of the grid
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }

    return 0;
}