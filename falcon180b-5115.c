//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 100
#define THRESHOLD 3

int grid[ROWS][COLS];
int numDrops = 0;

void initGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void displayGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    if (count == 0) {
        printf("No more drops.\n");
        return;
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                x = rand() % 3 - 1 + i;
                y = rand() % 3 - 1 + j;
                if (x >= 0 && x < ROWS && y >= 0 && y < COLS && grid[x][y] == 0) {
                    grid[x][y] = 1;
                }
            }
        }
    }
    numDrops++;
}

int main() {
    srand(time(NULL));
    initGrid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            numDrops++;
        }
    }
    printf("Grid after %d drops:\n", numDrops);
    displayGrid();
    while (1) {
        percolate();
        printf("Grid after %d drops:\n", numDrops);
        displayGrid();
        if (numDrops == DROPS) {
            break;
        }
    }
    return 0;
}