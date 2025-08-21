//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: inquisitive
// C Program to Simulate Percolation

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define N 10

// Probability of a cell being open
#define P 0.5

// Cell states
#define CLOSED 0
#define OPEN 1
#define PERCOLATED 2

// Function to create a grid of cells
int** create_grid() {
    int** grid = (int**)malloc(N * sizeof(int*));
    for (int i = 0; i < N; i++) {
        grid[i] = (int*)malloc(N * sizeof(int));
    }
    return grid;
}

// Function to open a cell
void open_cell(int** grid, int row, int col) {
    if (row < 0 || row >= N || col < 0 || col >= N) {
        return;
    }
    if (grid[row][col] != CLOSED) {
        return;
    }
    grid[row][col] = OPEN;
}

// Function to check if a cell is open
int is_open(int** grid, int row, int col) {
    if (row < 0 || row >= N || col < 0 || col >= N) {
        return 0;
    }
    return grid[row][col] == OPEN;
}

// Function to check if a cell is percolated
int is_percolated(int** grid, int row, int col) {
    if (row < 0 || row >= N || col < 0 || col >= N) {
        return 0;
    }
    return grid[row][col] == PERCOLATED;
}

// Function to check if the grid percolates
int does_grid_percolate(int** grid) {
    for (int i = 0; i < N; i++) {
        if (is_percolated(grid, i, 0)) {
            return 1;
        }
    }
    return 0;
}

// Function to simulate percolation
void simulate_percolation(int** grid) {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if ((double)rand() / RAND_MAX < P) {
                open_cell(grid, i, j);
            }
        }
    }
    for (int i = 0; i < N; i++) {
        if (is_open(grid, i, 0)) {
            dfs(grid, i, 0);
        }
    }
}

// Function to perform depth-first search from a given cell
void dfs(int** grid, int row, int col) {
    if (row < 0 || row >= N || col < 0 || col >= N) {
        return;
    }
    if (is_percolated(grid, row, col)) {
        return;
    }
    if (!is_open(grid, row, col)) {
        return;
    }
    grid[row][col] = PERCOLATED;
    dfs(grid, row-1, col);
    dfs(grid, row+1, col);
    dfs(grid, row, col-1);
    dfs(grid, row, col+1);
}

// Function to print the grid
void print_grid(int** grid) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int** grid = create_grid();
    simulate_percolation(grid);
    print_grid(grid);
    if (does_grid_percolate(grid)) {
        printf("The grid percolates!");
    } else {
        printf("The grid does not percolate.");
    }
    return 0;
}