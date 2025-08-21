//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

void percolation_simulator(int n) {
    int i, j, k, l;
    int grid[N][N];
    int percolates = 0;

    // Initialize the grid with random values
    srand(time(NULL));
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Perform the percolation simulation
    for (k = 0; k < n; k++) {
        // Choose a random site to open
        i = rand() % N;
        j = rand() % N;

        // Open the site
        grid[i][j] = 1;

        // Check if the system percolates
        if (is_percolated(grid, N)) {
            percolates++;
        }
    }

    // Print the results
    printf("Percolation probability: %f\n", (double) percolates / n);
}

int is_percolated(int grid[N][N], int n) {
    int i, j;

    // Check if there is a path from the top to the bottom
    for (i = 0; i < n; i++) {
        if (grid[0][i] == 1) {
            return 1;
        }
    }

    // Check if there is a path from the bottom to the top
    for (i = n - 1; i >= 0; i--) {
        if (grid[n - 1][i] == 1) {
            return 1;
        }
    }

    return 0;
}

int main() {
    percolation_simulator(1000);
    return 0;
}