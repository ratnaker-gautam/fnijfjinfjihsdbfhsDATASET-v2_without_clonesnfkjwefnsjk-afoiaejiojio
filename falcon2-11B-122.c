//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printGrid(int grid[10][10], int width, int height) {
    for(int i = 0; i < height; i++) {
        for(int j = 0; j < width; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void randomizeGrid(int grid[10][10]) {
    for(int i = 0; i < 10; i++) {
        for(int j = 0; j < 10; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

int main() {
    int grid[10][10];
    int width = 10, height = 10;
    randomizeGrid(grid);

    int numPercolated = 0;
    int numIterations = 1000;

    for(int i = 0; i < numIterations; i++) {
        numPercolated = 0;

        for(int x = 0; x < width; x++) {
            for(int y = 0; y < height; y++) {
                if(grid[x][y] == 1 && (x == 0 || grid[x-1][y] == 1) && (y == 0 || grid[x][y-1] == 1)) {
                    grid[x][y] = 2;
                    numPercolated++;
                }
            }
        }
    }

    printf("Percolation Simulation Results\n");
    printf("Total number of iterations: %d\n", numIterations);
    printf("Number of sites percolated: %d\n", numPercolated);

    printGrid(grid, width, height);

    return 0;
}