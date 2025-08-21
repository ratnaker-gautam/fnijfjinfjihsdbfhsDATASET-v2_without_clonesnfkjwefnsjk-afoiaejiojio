//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500
#define THRESHOLD 3

int grid[ROWS][COLS];
int numDrops;

void initGrid() {
    srand(time(0));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void printGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int countAdjacentDrops(int r, int c) {
    int count = 0;
    if (r > 0 && grid[r-1][c] == 1) count++;
    if (c > 0 && grid[r][c-1] == 1) count++;
    if (r < ROWS-1 && grid[r+1][c] == 1) count++;
    if (c < COLS-1 && grid[r][c+1] == 1) count++;
    return count;
}

void percolate(int r, int c) {
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) return;
    if (grid[r][c] == 0) {
        grid[r][c] = 1;
        numDrops++;
    }
}

int main() {
    initGrid();
    printGrid();
    int r, c;
    for (int i = 0; i < DROPS; i++) {
        r = rand() % ROWS;
        c = rand() % COLS;
        if (countAdjacentDrops(r, c) >= THRESHOLD) {
            percolate(r, c);
        }
    }
    printGrid();
    printf("Number of drops: %d\n", numDrops);
    return 0;
}