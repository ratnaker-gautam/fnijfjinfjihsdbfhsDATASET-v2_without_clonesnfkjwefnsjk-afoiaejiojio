//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define P 0.5

int main() {
    int grid[N][N];
    int i, j;

    // Initialize the grid.
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }

    // Open sites with probability P.
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if ((double)rand() / RAND_MAX < P) {
                grid[i][j] = 1;
            }
        }
    }

    // Print the grid.
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Check for percolation.
    int percolates = 0;
    for (i = 0; i < N; i++) {
        if (grid[i][0] == 1) {
            percolates = 1;
            break;
        }
    }

    // Print the result.
    if (percolates) {
        printf("The grid percolates.\n");
    } else {
        printf("The grid does not percolate.\n");
    }

    return 0;
}