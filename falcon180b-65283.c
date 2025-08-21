//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define ROWS 20
#define COLS 30
#define DROPS 500
#define THRESHOLD 3

int grid[ROWS][COLS];
int numDrops;
int connectedComp = 0;
int topRow, bottomRow;

void initGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void drawGrid() {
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

int countAdj(int r, int c) {
    int count = 0;
    if (r > 0 && grid[r-1][c] == 1) count++;
    if (c > 0 && grid[r][c-1] == 1) count++;
    if (r < ROWS-1 && grid[r+1][c] == 1) count++;
    if (c < COLS-1 && grid[r][c+1] == 1) count++;
    return count;
}

void percolate(int r, int c) {
    grid[r][c] = 1;
    connectedComp++;
    numDrops++;
    if (r == 0 || grid[r-1][c]!= 1) topRow = r;
    if (r == ROWS-1 || grid[r+1][c]!= 1) bottomRow = r;
}

int main() {
    srand(time(NULL));
    initGrid();
    for (int i = 0; i < DROPS; i++) {
        int r = rand() % ROWS;
        int c = rand() % COLS;
        if (grid[r][c] == 0 && countAdj(r, c) == THRESHOLD) {
            percolate(r, c);
        }
    }
    drawGrid();
    printf("Number of drops: %d\n", numDrops);
    printf("Number of connected components: %d\n", connectedComp);
    printf("Top row: %d\n", topRow);
    printf("Bottom row: %d\n", bottomRow);
    return 0;
}