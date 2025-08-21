//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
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
}

void displayGrid() {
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

void percolate() {
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % ROWS;
        y = rand() % COLS;
        if (grid[x][y] == 1) {
            grid[x][y] = 0;
            if (checkNeighbors(x, y)) {
                grid[x][y] = 1;
            }
        } else if (grid[x][y] == 0) {
            grid[x][y] = 1;
            if (!checkNeighbors(x, y)) {
                grid[x][y] = 0;
            }
        }
    }
}

int checkNeighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1) {
        count++;
    }
    if (x < ROWS-1 && grid[x+1][y] == 1) {
        count++;
    }
    if (y > 0 && grid[x][y-1] == 1) {
        count++;
    }
    if (y < COLS-1 && grid[x][y+1] == 1) {
        count++;
    }
    if (count >= THRESHOLD) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    initGrid();
    displayGrid();
    percolate();
    displayGrid();
    return 0;
}