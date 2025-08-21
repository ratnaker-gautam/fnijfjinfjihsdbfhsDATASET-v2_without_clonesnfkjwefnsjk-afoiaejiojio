//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000
#define THRESHOLD 3

int grid[ROWS][COLS];
int numDrops;

void initGrid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    numDrops = 0;
}

void displayGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate(int x, int y) {
    if (x < 0 || x >= ROWS || y < 0 || y >= COLS) {
        return;
    }
    if (grid[x][y] == 1) {
        grid[x][y] = 2;
        numDrops++;
        if (x > 0 && grid[x - 1][y] == 1) {
            percolate(x - 1, y);
        }
        if (x < ROWS - 1 && grid[x + 1][y] == 1) {
            percolate(x + 1, y);
        }
        if (y > 0 && grid[x][y - 1] == 1) {
            percolate(x, y - 1);
        }
        if (y < COLS - 1 && grid[x][y + 1] == 1) {
            percolate(x, y + 1);
        }
    }
}

int main() {
    initGrid();
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % ROWS;
        y = rand() % COLS;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            percolate(x, y);
            numDrops++;
        }
    }
    displayGrid();
    printf("Number of drops: %d\n", numDrops);
    return 0;
}