//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdbool.h>

#define ROWS 10
#define COLS 10

// Function to initialize the grid with 1s (empty cells) and 0s (filled cells)
void initializeGrid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

// Function to fill a cell in the grid
void fillCell(int grid[ROWS][COLS], int i, int j) {
    if (grid[i][j] == 0) {
        grid[i][j] = 1; // Fill the cell
    }
}

// Function to simulate the percolation process
void simulatePercolation(int grid[ROWS][COLS]) {
    int count = 0;
    int r, c;
    while (count < ROWS * COLS) {
        r = rand() % ROWS;
        c = rand() % COLS;
        fillCell(grid, r, c);
        count++;
    }
}

// Function to print the grid
void printGrid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int grid[ROWS][COLS];
    initializeGrid(grid);
    printf("Initial grid:\n");
    printGrid(grid);

    simulatePercolation(grid);
    printf("\nAfter percolation:\n");
    printGrid(grid);

    printf("\nFinal grid:\n");
    printGrid(grid);

    return 0;
}