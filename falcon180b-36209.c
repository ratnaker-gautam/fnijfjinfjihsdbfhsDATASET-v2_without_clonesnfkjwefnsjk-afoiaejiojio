//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 1000
#define ROWS 20
#define COLS 10

int grid[ROWS][COLS];
int numDrops;
int numFilled;

void initGrid() {
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void drop(int row, int col) {
    if(row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return;
    }
    if(grid[row][col] == 1) {
        grid[row][col] = 2;
        numFilled++;
    } else {
        grid[row][col] = 1;
        numFilled++;
    }
}

void checkNeighbors(int row, int col) {
    if(row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return;
    }
    if(grid[row][col] == 1) {
        if(row > 0 && grid[row-1][col] == 1) {
            drop(row-1, col);
        }
        if(row < ROWS-1 && grid[row+1][col] == 1) {
            drop(row+1, col);
        }
        if(col > 0 && grid[row][col-1] == 1) {
            drop(row, col-1);
        }
        if(col < COLS-1 && grid[row][col+1] == 1) {
            drop(row, col+1);
        }
    }
}

void percolate() {
    srand(time(NULL));
    for(int i = 0; i < DROPS; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        drop(row, col);
        checkNeighbors(row, col);
    }
}

void printGrid() {
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            if(grid[i][j] == 0) {
                printf(" ");
            } else if(grid[i][j] == 1) {
                printf("X");
            } else {
                printf("O");
            }
        }
        printf("\n");
    }
}

int main() {
    initGrid();
    percolate();
    printGrid();
    printf("Total drops: %d\n", numDrops);
    printf("Total filled: %d\n", numFilled);
    return 0;
}