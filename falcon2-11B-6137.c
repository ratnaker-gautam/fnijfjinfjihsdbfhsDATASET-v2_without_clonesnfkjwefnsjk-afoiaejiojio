//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int percolate(int grid[20][20], int row, int col, int width, int height) {
    if (row >= height || col >= width) {
        return 0;
    }

    grid[row][col] = 1;
    int openNeighbors = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int newRow = row + i;
            int newCol = col + j;
            if (newRow >= 0 && newRow < height && newCol >= 0 && newCol < width) {
                if (grid[newRow][newCol] == 0) {
                    openNeighbors++;
                }
            }
        }
    }

    if (openNeighbors == 0 || openNeighbors > 2) {
        return 0;
    }
    return 1;
}

int main() {
    int grid[20][20] = {0};
    int width = 20;
    int height = 20;
    srand(time(NULL));

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int random = rand() % 2;
            grid[i][j] = random;
        }
    }

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (grid[i][j] == 0) {
                if (percolate(grid, i, j, width, height)) {
                    printf("Percolation found at (%d, %d) with %d neighbors\n", i, j, grid[i][j]);
                }
            }
        }
    }

    return 0;
}