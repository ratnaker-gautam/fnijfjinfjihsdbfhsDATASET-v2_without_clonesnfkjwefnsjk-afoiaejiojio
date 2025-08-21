//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define POROSITY 0.5
#define DROPS 1000

typedef struct {
    int row;
    int col;
    int status;
} Cell;

Cell grid[ROWS][COLS];
int numDrops;
int topRow;

void initGrid() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j].status = 0;
        }
    }
    topRow = 0;
    numDrops = 0;
}

void addDrop() {
    int i = rand() % ROWS;
    int j = rand() % COLS;
    if (grid[i][j].status == 0) {
        grid[i][j].status = 1;
        grid[i][j].row = i;
        grid[i][j].col = j;
        numDrops++;
    }
}

void percolate() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j].status == 1) {
                if (i > 0 && grid[i - 1][j].status == 0) {
                    grid[i - 1][j].status = 1;
                    grid[i - 1][j].row = i - 1;
                    grid[i - 1][j].col = j;
                    numDrops++;
                }
                if (i < ROWS - 1 && grid[i + 1][j].status == 0) {
                    grid[i + 1][j].status = 1;
                    grid[i + 1][j].row = i + 1;
                    grid[i + 1][j].col = j;
                    numDrops++;
                }
                if (j > 0 && grid[i][j - 1].status == 0) {
                    grid[i][j - 1].status = 1;
                    grid[i][j - 1].row = i;
                    grid[i][j - 1].col = j - 1;
                    numDrops++;
                }
                if (j < COLS - 1 && grid[i][j + 1].status == 0) {
                    grid[i][j + 1].status = 1;
                    grid[i][j + 1].row = i;
                    grid[i][j + 1].col = j + 1;
                    numDrops++;
                }
            }
        }
    }
}

void printGrid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j].status == 0) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

int main() {
    initGrid();
    int i;
    for (i = 0; i < DROPS; i++) {
        addDrop();
    }
    percolate();
    printGrid();
    printf("Total drops: %d\n", numDrops);
    return 0;
}