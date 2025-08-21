//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 0.5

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

int countNeighbors(int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[row + i][col + j] == 1) {
                count++;
            }
        }
    }
    return count;
}

void percolate() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                int neighbors = countNeighbors(i, j);
                if (neighbors < THRESHOLD) {
                    grid[i][j] = 0;
                }
            }
        }
    }
}

void drop() {
    int row = rand() % ROWS;
    int col = rand() % COLS;
    if (grid[row][col] == 0) {
        grid[row][col] = 1;
        numDrops++;
    }
}

int main() {
    initGrid();
    int drops = 0;
    while (drops < DROPS) {
        displayGrid();
        drop();
        percolate();
        drops++;
    }
    printf("Total drops: %d\n", numDrops);
    return 0;
}