//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: automated
/*
 * Percolation Simulator
 *
 * This program simulates the percolation of water through a grid of blocks
 * with a specified probability of a block being filled with water.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10 // number of rows and columns in the grid
#define P 0.5 // probability of a block being filled with water

// define the grid as a 2D array of integers
int grid[N][N];

// function to initialize the grid with random values
void init_grid() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// function to print the grid
void print_grid() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// function to check if the system is percolated
int is_percolated() {
    int i, j;
    for (i = 0; i < N; i++) {
        if (grid[i][0] == 1) {
            return 1;
        }
    }
    return 0;
}

// function to run the simulation
void run_simulation() {
    int i, j, k;
    for (k = 0; k < 100; k++) {
        init_grid();
        print_grid();
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                if (grid[i][j] == 1 && grid[i-1][j] == 1) {
                    grid[i][j] = 2;
                }
                if (grid[i][j] == 1 && grid[i][j-1] == 1) {
                    grid[i][j] = 2;
                }
                if (grid[i][j] == 1 && grid[i+1][j] == 1) {
                    grid[i][j] = 2;
                }
                if (grid[i][j] == 1 && grid[i][j+1] == 1) {
                    grid[i][j] = 2;
                }
            }
        }
        print_grid();
        if (is_percolated()) {
            printf("System percolated after %d steps.\n", k);
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    run_simulation();
    return 0;
}