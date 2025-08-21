//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 50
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
}

void displayGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 0) {
                printf("  ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

int countAdjacentDrops(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1) count++;
    if (x < COLS-1 && grid[x+1][y] == 1) count++;
    if (y > 0 && grid[x][y-1] == 1) count++;
    if (y < ROWS-1 && grid[x][y+1] == 1) count++;
    return count;
}

void percolate(int x, int y) {
    if (y == COLS-1) {
        printf("Drop %d reached the bottom!\n", numDrops);
        numDrops++;
    } else if (countAdjacentDrops(x, y) >= THRESHOLD) {
        grid[x][y] = 1;
    } else {
        grid[x][y] = 0;
    }
}

int main() {
    initGrid();
    displayGrid();
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % ROWS;
        y = rand() % COLS;
        percolate(x, y);
        displayGrid();
        usleep(100000);
    }
    return 0;
}