//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid size
#define N 20

// Probability of a site being open
#define P 0.5

// Number of simulations
#define RUNS 1000

// Initialize the grid
void init_grid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = (rand() < RAND_MAX * P) ? 1 : 0;
        }
    }
}

// Print the grid
void print_grid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Check if the grid percolates
int percolates(int grid[N][N]) {
    // Initialize the visited array
    int visited[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            visited[i][j] = 0;
        }
    }

    // Perform a depth-first search from the top row
    for (int j = 0; j < N; j++) {
        if (grid[0][j] == 1) {
            if (dfs(grid, visited, 0, j)) {
                return 1;
            }
        }
    }

    // No path from top to bottom
    return 0;
}

// Perform a depth-first search from the given cell
int dfs(int grid[N][N], int visited[N][N], int i, int j) {
    // Mark the cell as visited
    visited[i][j] = 1;

    // Check if the cell is at the bottom row
    if (i == N - 1) {
        return 1;
    }

    // Check if the cell is open and has not been visited
    if (grid[i + 1][j] == 1 && visited[i + 1][j] == 0) {
        if (dfs(grid, visited, i + 1, j)) {
            return 1;
        }
    }

    // Check if the cell is open and has not been visited
    if (grid[i][j + 1] == 1 && visited[i][j + 1] == 0) {
        if (dfs(grid, visited, i, j + 1)) {
            return 1;
        }
    }

    // Check if the cell is open and has not been visited
    if (grid[i][j - 1] == 1 && visited[i][j - 1] == 0) {
        if (dfs(grid, visited, i, j - 1)) {
            return 1;
        }
    }

    // No path from the given cell to the bottom row
    return 0;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the grid
    int grid[N][N];
    init_grid(grid);

    // Print the grid
    // print_grid(grid);

    // Check if the grid percolates
    int count = 0;
    for (int i = 0; i < RUNS; i++) {
        if (percolates(grid)) {
            count++;
        }
        init_grid(grid);
    }

    // Print the probability of percolation
    printf("Probability of percolation: %f\n", (double)count / RUNS);

    return 0;
}