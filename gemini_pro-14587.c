//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10  // grid size
#define P 0.5 // probability of a site being open

// recursive function to perform percolation
int percolate(int grid[N][N], int x, int y) {
    // base case: if we've reached the bottom of the grid, we're done
    if (y == N - 1) {
        return 1;
    }

    // recursive case: if the current site is open, check the sites below it
    if (grid[x][y] == 1) {
        return percolate(grid, x, y + 1) || percolate(grid, x - 1, y + 1) || percolate(grid, x + 1, y + 1);
    }

    // if the current site is closed, we're done
    else {
        return 0;
    }
}

// main function to generate a grid and perform percolation
int main() {
    // initialize the random number generator
    srand(time(NULL));

    // create a grid of size N x N
    int grid[N][N];

    // populate the grid with open and closed sites
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = (double)rand() / RAND_MAX < P ? 1 : 0;
        }
    }

    // print the grid
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // perform percolation
    int result = percolate(grid, 0, 0);

    // print the result
    printf("Percolation: %s\n", result ? "yes" : "no");

    return 0;
}