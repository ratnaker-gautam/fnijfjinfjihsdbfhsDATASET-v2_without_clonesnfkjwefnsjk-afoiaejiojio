//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define POROSITY 0.5
#define DROPS 1000

int grid[ROWS][COLS];
int numDrops = 0;

void initGrid() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = -1;
            } else {
                grid[i][j] = 0;
            }
        }
    }
}

int isValid(int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
        return 1;
    } else {
        return 0;
    }
}

void percolate(int row, int col) {
    if (isValid(row, col) && grid[row][col] == -1) {
        grid[row][col] = 1;
        numDrops++;
    }
}

void displayGrid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == -1) {
                printf("X ");
            } else if (grid[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    initGrid();
    int i, j;
    for (i = 0; i < DROPS; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (isValid(row, col) && grid[row][col] == 0) {
            percolate(row, col);
        }
    }
    displayGrid();
    printf("Total drops: %d\n", numDrops);
    return 0;
}