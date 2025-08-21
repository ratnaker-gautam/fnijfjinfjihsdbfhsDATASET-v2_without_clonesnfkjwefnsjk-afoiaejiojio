//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: innovative
// Percolation Simulator
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define P 0.5

typedef struct {
    int x, y;
} coordinate;

// Function to check if a coordinate is valid
int isValid(coordinate c) {
    return (c.x >= 0 && c.x < N) && (c.y >= 0 && c.y < N);
}

// Function to check if a site is open
int isOpen(int grid[N][N], coordinate c) {
    if (!isValid(c)) {
        return 0;
    }
    return grid[c.x][c.y] == 1;
}

// Function to check if a site is full
int isFull(int grid[N][N], coordinate c) {
    if (!isValid(c)) {
        return 0;
    }
    return grid[c.x][c.y] == 2;
}

// Function to check if a site is percolated
int isPercolated(int grid[N][N], coordinate c) {
    if (!isValid(c)) {
        return 0;
    }
    if (c.x == 0) {
        return isFull(grid, c);
    }
    return isFull(grid, c) && (isPercolated(grid, (coordinate){c.x - 1, c.y}) || isPercolated(grid, (coordinate){c.x, c.y - 1}));
}

// Function to open a site
void openSite(int grid[N][N], coordinate c) {
    if (isValid(c)) {
        grid[c.x][c.y] = 1;
    }
}

// Function to close a site
void closeSite(int grid[N][N], coordinate c) {
    if (isValid(c)) {
        grid[c.x][c.y] = 2;
    }
}

// Function to simulate the percolation process
void simulate(int grid[N][N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (grid[i][j] == 0) {
                if (rand() / (double)RAND_MAX < P) {
                    openSite(grid, (coordinate){i, j});
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int grid[N][N] = {0};
    simulate(grid);

    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (isOpen(grid, (coordinate){i, j})) {
                printf("(%d, %d) is open\n", i, j);
            } else if (isFull(grid, (coordinate){i, j})) {
                printf("(%d, %d) is full\n", i, j);
            }
        }
    }

    return 0;
}