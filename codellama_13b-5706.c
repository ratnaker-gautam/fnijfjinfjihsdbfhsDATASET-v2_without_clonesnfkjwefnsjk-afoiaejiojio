//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define M 100

int main() {
    int i, j, k, l;
    int grid[N][M];
    int open_sites = 0;
    int percolates = 0;

    srand(time(NULL));

    // Initialize grid
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Open sites
    for (k = 0; k < N * M; k++) {
        i = rand() % N;
        j = rand() % M;
        if (grid[i][j] == 0) {
            open_sites++;
            grid[i][j] = 1;
        }
    }

    // Check for percolation
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (grid[i][j] == 1 && (i == 0 || grid[i - 1][j] == 1)) {
                percolates = 1;
                break;
            }
        }
        if (percolates == 1) {
            break;
        }
    }

    // Print results
    printf("Number of open sites: %d\n", open_sites);
    printf("Percolates: %d\n", percolates);

    return 0;
}