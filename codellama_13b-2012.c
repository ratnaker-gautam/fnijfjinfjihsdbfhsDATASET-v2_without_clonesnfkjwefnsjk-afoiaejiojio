//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // number of grid rows and columns
#define PROB 0.2 // probability of a site being open at initialization
#define MAX_ITER 1000 // maximum number of iterations

int main() {
    int i, j;
    double p = PROB;
    int open_sites = N * N * p;
    int grid[N][N];

    // initialize grid with random values
    srand(time(NULL));
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (rand() / (double)RAND_MAX < p) {
                grid[i][j] = 1;
            } else {
                grid[i][j] = 0;
            }
        }
    }

    // iterate through grid and check for percolation
    int percolated = 0;
    for (i = 0; i < MAX_ITER; i++) {
        if (percolated) {
            break;
        }

        // check if grid is percolated
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                if (grid[i][j] == 1 && (i == 0 || grid[i-1][j] == 1) && (j == 0 || grid[i][j-1] == 1)) {
                    percolated = 1;
                    break;
                }
            }
        }

        // update grid
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                if (grid[i][j] == 1) {
                    if (i == 0 || grid[i-1][j] == 1) {
                        grid[i][j] = 0;
                    }
                    if (j == 0 || grid[i][j-1] == 1) {
                        grid[i][j] = 0;
                    }
                }
            }
        }
    }

    // print final grid state
    printf("Final grid state:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}