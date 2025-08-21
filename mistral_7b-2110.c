//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int grid[SIZE][SIZE];
    int width;
    int height;
} PercolationGrid;

void initGrid(PercolationGrid* grid);
bool isFull(PercolationGrid grid, int row, int col);
bool placeDroplet(PercolationGrid* grid, int row, int col);
bool percolates(PercolationGrid grid);
void printGrid(PercolationGrid grid);

int main() {
    PercolationGrid grid;
    int rows, cols;
    int numDroplets;

    initGrid(&grid);
    printf("Enter the number of droplets to be placed: ");
    scanf("%d", &numDroplets);

    srand(time(NULL));

    for (int i = 0; i < numDroplets; i++) {
        do {
            rows = rand() % SIZE;
            cols = rand() % SIZE;
        } while (isFull(grid, rows, cols));

        if (placeDroplet(&grid, rows, cols)) {
            printf("Droplet placed at (%d, %d)\n", rows, cols);
        }
    }

    if (percolates(grid)) {
        printf("Percolation occurred!\n");
    } else {
        printf("No percolation occurred.\n");
    }

    printGrid(grid);

    return 0;
}

void initGrid(PercolationGrid* grid) {
    grid->width = SIZE;
    grid->height = SIZE;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid->grid[i][j] = 0;
        }
    }
}

bool isFull(PercolationGrid grid, int row, int col) {
    return (row < 0 || row >= grid.height || col < 0 || col >= grid.width || grid.grid[row][col] != 0);
}

bool placeDroplet(PercolationGrid* grid, int row, int col) {
    if (!isFull(*grid, row, col)) {
        grid->grid[row][col] = 1;
        return true;
    }

    return false;
}

bool percolates(PercolationGrid grid) {
    for (int i = 0; i < SIZE; i++) {
        if (grid.grid[SIZE - 1][i] == 1) {
            return true;
        }
    }

    return false;
}

void printGrid(PercolationGrid grid) {
    for (int i = 0; i < grid.height; i++) {
        for (int j = 0; j < grid.width; j++) {
            printf("%d ", grid.grid[i][j]);
        }
        printf("\n");
    }
}