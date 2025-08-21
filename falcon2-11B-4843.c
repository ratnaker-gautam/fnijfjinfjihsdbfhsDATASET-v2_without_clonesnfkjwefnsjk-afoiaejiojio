//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define CELLS_ON_BOUNDARY 4
#define INITIAL_CELLS_ON 1
#define PERCENT_ON 50
#define CELLS_TO_PERCENT_ON (int)(PERCENT_ON * 100 / (1 - PERCENT_ON))

int main() {
    int grid[ROWS][COLS];
    int i, j, k, l, m, n, p, q, r, s, t, u, v, w, x, y, z, count;
    int numCellsOn;
    int numOnLeft, numOnRight, numOnTop, numOnBottom;

    srand(time(NULL));

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }

    numCellsOn = INITIAL_CELLS_ON;

    for (i = 0; i < CELLS_TO_PERCENT_ON; i++) {
        for (j = 0; j < CELLS_TO_PERCENT_ON; j++) {
            for (k = 0; k < CELLS_TO_PERCENT_ON; k++) {
                for (l = 0; l < CELLS_TO_PERCENT_ON; l++) {
                    grid[i][j] = 1;
                    grid[i][k] = 1;
                    grid[j][k] = 1;
                    grid[k][l] = 1;
                }
            }
        }
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                numCellsOn++;
            }
        }
    }

    printf("Initial cells on: %d\n", numCellsOn);

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                numOnLeft = 0;
                numOnRight = 0;
                numOnTop = 0;
                numOnBottom = 0;

                for (k = -1; k <= 1; k++) {
                    for (l = -1; l <= 1; l++) {
                        if (k == 0 && l == 0) {
                            continue;
                        }

                        if (i + k >= 0 && i + k < ROWS && j + l >= 0 && j + l < COLS) {
                            if (grid[i + k][j + l] == 1) {
                                numOnLeft++;
                            }
                            if (grid[i + k][j + l] == 0) {
                                numOnRight++;
                            }
                            if (grid[i + k][j + l] == 0) {
                                numOnTop++;
                            }
                            if (grid[i + k][j + l] == 0) {
                                numOnBottom++;
                            }
                        }
                    }
                }

                if (numOnLeft > CELLS_ON_BOUNDARY && numOnRight > CELLS_ON_BOUNDARY && numOnTop > CELLS_ON_BOUNDARY && numOnBottom > CELLS_ON_BOUNDARY) {
                    grid[i][j] = 1;
                } else {
                    grid[i][j] = 0;
                }
            }
        }
    }

    printf("Final cells on: %d\n", numCellsOn);

    return 0;
}