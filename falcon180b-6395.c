//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500
#define THRESHOLD 3

int grid[ROWS][COLS];
int numDrops = 0;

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
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int checkNeighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1) {
        count++;
    }
    if (x < COLS-1 && grid[x+1][y] == 1) {
        count++;
    }
    if (y > 0 && grid[x][y-1] == 1) {
        count++;
    }
    if (y < ROWS-1 && grid[x][y+1] == 1) {
        count++;
    }
    return count;
}

int percolate(int x, int y) {
    if (x < 0 || x >= COLS || y < 0 || y >= ROWS) {
        return 0;
    }
    if (grid[y][x] == 1) {
        return 1;
    }
    int neighbors = checkNeighbors(x, y);
    if (neighbors == THRESHOLD) {
        grid[y][x] = 1;
        numDrops++;
        return 1;
    } else if (neighbors > 0 && grid[y][x] == 0) {
        grid[y][x] = 2;
    }
    return 0;
}

int main() {
    initGrid();
    displayGrid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % COLS;
        int y = rand() % ROWS;
        percolate(x, y);
    }
    displayGrid();
    printf("Total drops: %d\n", numDrops);
    return 0;
}