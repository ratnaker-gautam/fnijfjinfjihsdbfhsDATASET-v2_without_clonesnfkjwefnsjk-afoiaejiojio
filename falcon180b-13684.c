//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50 // size of the grid
#define MAX_NEIGHBOURS 8 // maximum number of neighbours

void initGrid(int grid[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void printGrid(int grid[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void countNeighbours(int grid[SIZE][SIZE], int x, int y, int count[MAX_NEIGHBOURS]) {
    int i, j, k = 0;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            if (x + i >= 0 && x + i < SIZE && y + j >= 0 && y + j < SIZE) {
                if (grid[x + i][y + j] == 1) {
                    count[k++] = 1;
                }
            }
        }
    }
}

void nextGeneration(int grid[SIZE][SIZE]) {
    int i, j, count[MAX_NEIGHBOURS];
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            countNeighbours(grid, i, j, count);
            if (grid[i][j] == 1) {
                if (count[0] < 2 || count[0] > 3) {
                    grid[i][j] = 0;
                }
            } else {
                if (count[0] == 3) {
                    grid[i][j] = 1;
                }
            }
        }
    }
}

int main() {
    srand(time(0));
    int grid[SIZE][SIZE];
    initGrid(grid);
    int count = 0;
    while (count < 100) {
        printGrid(grid);
        printf("\nPress enter to continue...");
        getchar();
        nextGeneration(grid);
        count++;
    }
    return 0;
}