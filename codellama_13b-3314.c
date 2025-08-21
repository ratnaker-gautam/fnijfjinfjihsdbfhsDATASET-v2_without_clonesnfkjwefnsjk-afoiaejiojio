//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: single-threaded
/*
 * Percolation Simulator Example Program
 *
 * This program simulates the percolation process on a random grid.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define P 0.5

int grid[N][N];

void init_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }
}

void fill_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (rand() / (double)RAND_MAX < P) {
                grid[i][j] = 1;
            }
        }
    }
}

int is_full(int i, int j) {
    if (i < 0 || i >= N || j < 0 || j >= N) {
        return 0;
    }
    if (grid[i][j] == 1) {
        return 1;
    }
    return 0;
}

int is_percolated(int i, int j) {
    if (i < 0 || i >= N || j < 0 || j >= N) {
        return 0;
    }
    if (grid[i][j] == 1) {
        return 1;
    }
    return 0;
}

void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    fill_grid();
    print_grid();
    return 0;
}