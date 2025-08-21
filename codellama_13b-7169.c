//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define TIMES 1000

int main() {
    int i, j, count = 0;
    int grid[N][N];

    // Initialize the grid with 0s
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }

    // Randomly open a few sites
    for (i = 0; i < N * N / 2; i++) {
        int row = rand() % N;
        int col = rand() % N;
        if (grid[row][col] == 0) {
            grid[row][col] = 1;
        }
    }

    // Simulate percolation
    for (i = 0; i < TIMES; i++) {
        int row = rand() % N;
        int col = rand() % N;
        if (grid[row][col] == 0) {
            grid[row][col] = 1;
            count++;
        }
    }

    // Print the final grid
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Print the number of open sites
    printf("Open sites: %d\n", count);

    return 0;
}