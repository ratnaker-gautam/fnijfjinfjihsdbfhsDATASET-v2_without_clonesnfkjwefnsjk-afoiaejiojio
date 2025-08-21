//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 30
#define NUM_NEIGHBORS 4
#define DROP_RATE 0.5
#define BLOCK_SIZE 10
#define TOTAL_BLOCKS (MAX_ROWS * MAX_COLS)
#define TOTAL_DROPS (MAX_ROWS * MAX_COLS * 2)

struct Cell {
    int x, y;
    int state;
};

int main() {
    srand(time(NULL));
    int numDrops = 0;
    struct Cell grid[MAX_ROWS][MAX_COLS];
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            grid[i][j].state = 1;
        }
    }
    int numRows = 0;
    int numCols = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (grid[i][j].state == 1) {
                numRows++;
            }
            if (grid[i][j].state == 1) {
                numCols++;
            }
        }
    }
    int numCells = numRows * numCols;
    int numDropsPerCell = TOTAL_DROPS / numCells;
    for (int i = 0; i < numCells; i++) {
        int x = rand() % numRows;
        int y = rand() % numCols;
        if (grid[x][y].state == 1) {
            grid[x][y].state = 0;
            numDrops++;
        }
    }
    printf("Number of drops: %d\n", numDrops);
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (grid[i][j].state == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
    return 0;
}