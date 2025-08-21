//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: configurable
/*
 * Percolation Simulator
 *
 * This program simulates the percolation of water through a network of
 * porous blocks. The network is represented as a 2D grid of cells,
 * with each cell having a probability of being filled with water. The
 * simulation starts with a random initial configuration of cells and
 * runs until all cells are filled with water or there is no way for
 * water to flow through the network.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 /* number of cells in each dimension */
#define P 0.5 /* probability of a cell being filled with water */

int main() {
    int grid[N][N]; /* 2D grid of cells */
    int i, j; /* loop variables */

    /* initialize the grid with random values */
    srand(time(NULL));
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    /* simulate the percolation of water through the network */
    while (1) {
        /* check if all cells are filled with water */
        int filled = 1;
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                if (grid[i][j] == 0) {
                    filled = 0;
                    break;
                }
            }
            if (!filled) break;
        }
        if (filled) break;

        /* find a random cell that is not filled with water */
        int x, y;
        do {
            x = rand() % N;
            y = rand() % N;
        } while (grid[x][y] != 0);

        /* check if the cell can flow water */
        if (x > 0 && grid[x-1][y] == 1) {
            grid[x][y] = 1;
        } else if (x < N-1 && grid[x+1][y] == 1) {
            grid[x][y] = 1;
        } else if (y > 0 && grid[x][y-1] == 1) {
            grid[x][y] = 1;
        } else if (y < N-1 && grid[x][y+1] == 1) {
            grid[x][y] = 1;
        }
    }

    /* print the final state of the grid */
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}