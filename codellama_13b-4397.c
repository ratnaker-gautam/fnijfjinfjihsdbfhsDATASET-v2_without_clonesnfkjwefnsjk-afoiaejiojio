//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: careful
// Percolation Simulator Example Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define P 0.1

int main() {
    int i, j, k, grid[N][N], open_sites = 0;
    double prob;

    // Initialize the grid with all closed sites
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }

    // Open a random site with probability P
    srand(time(NULL));
    for (k = 0; k < N * N * P; k++) {
        i = rand() % N;
        j = rand() % N;
        if (grid[i][j] == 0) {
            grid[i][j] = 1;
            open_sites++;
        }
    }

    // Simulate the percolation process
    while (open_sites < N * N) {
        // Choose a random site
        i = rand() % N;
        j = rand() % N;

        // If the site is closed, open it with probability P
        if (grid[i][j] == 0) {
            prob = (double) rand() / RAND_MAX;
            if (prob < P) {
                grid[i][j] = 1;
                open_sites++;
            }
        }
    }

    // Print the final grid
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}