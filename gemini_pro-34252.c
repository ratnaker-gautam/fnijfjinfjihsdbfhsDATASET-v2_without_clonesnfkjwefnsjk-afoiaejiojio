//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 10

// Grid of cells
bool grid[N][N];

// Initialize the grid with all cells closed
void init_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = false;
        }
    }
}

// Open a cell at the given coordinates
void open_cell(int x, int y) {
    grid[x][y] = true;
}

// Check if a cell is open
bool is_open(int x, int y) {
    return grid[x][y];
}

// Check if a cell is part of the percolating cluster
bool is_percolating(int x, int y) {
    // Check if the cell is open
    if (!is_open(x, y)) {
        return false;
    }

    // Check if the cell is connected to the top of the grid
    if (x == 0) {
        return true;
    }

    // Check if the cell is connected to the bottom of the grid
    if (x == N - 1) {
        return true;
    }

    // Check if the cell is connected to the left or right of the grid
    if (is_open(x - 1, y) || is_open(x + 1, y)) {
        return true;
    }

    // The cell is not connected to the percolating cluster
    return false;
}

// Print the grid
void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%c ", is_open(i, j) ? 'O' : 'X');
        }
        printf("\n");
    }
}

int main() {
    // Initialize the grid
    init_grid();

    // Open some cells
    open_cell(0, 0);
    open_cell(1, 2);
    open_cell(2, 3);
    open_cell(3, 4);
    open_cell(4, 5);

    // Print the grid
    print_grid();

    // Check if the grid percolates
    bool percolates = false;
    for (int i = 0; i < N; i++) {
        if (is_percolating(N - 1, i)) {
            percolates = true;
            break;
        }
    }

    // Print the result
    printf("The grid %s percolate.\n", percolates ? "does" : "does not");

    return 0;
}