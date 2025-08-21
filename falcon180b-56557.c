//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define NEIGHBORS 4

int grid[ROWS][COLS];
int topRow = 0;
int bottomRow = ROWS - 1;
int numPercolations = 0;

void initializeGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void printGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate(int x, int y) {
    int count = 0;
    if (y > 0 && grid[x][y - 1] == 1) {
        count++;
    }
    if (y < COLS - 1 && grid[x][y + 1] == 1) {
        count++;
    }
    if (x > 0 && grid[x - 1][y] == 1) {
        count++;
    }
    if (x < ROWS - 1 && grid[x + 1][y] == 1) {
        count++;
    }
    if (count == 1) {
        grid[x][y] = 1;
        numPercolations++;
    }
}

void simulatePercolation() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (i == topRow || i == bottomRow || j == 0 || j == COLS - 1) {
                grid[i][j] = 1;
            } else {
                int random = rand() % 100;
                if (random < 50) {
                    grid[i][j] = 1;
                }
            }
        }
    }
    for (int i = topRow + 1; i < bottomRow; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                percolate(i, j);
            }
        }
    }
}

int main() {
    initializeGrid();
    simulatePercolation();
    printGrid();
    printf("\nNumber of percolations: %d\n", numPercolations);
    return 0;
}