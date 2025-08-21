//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 10000
#define THRESHOLD 0.5

typedef struct {
    int row;
    int col;
} Cell;

Cell grid[ROWS][COLS];
int numDrops;

void initGrid() {
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            grid[i][j].row = i;
            grid[i][j].col = j;
        }
    }
    numDrops = 0;
}

void addDrop() {
    int row = rand() % ROWS;
    int col = rand() % COLS;

    if(grid[row][col].row == -1) {
        grid[row][col].row = row;
        grid[row][col].col = col;
        numDrops++;
    }
}

void percolate() {
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            if(grid[i][j].row!= -1) {
                int count = 0;
                if(i > 0 && grid[i-1][j].row!= -1) count++;
                if(i < ROWS-1 && grid[i+1][j].row!= -1) count++;
                if(j > 0 && grid[i][j-1].row!= -1) count++;
                if(j < COLS-1 && grid[i][j+1].row!= -1) count++;

                if(count == 4) {
                    grid[i][j].row = -1;
                    numDrops--;
                }
            }
        }
    }
}

void printGrid() {
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            if(grid[i][j].row == -1) {
                printf(".");
            } else {
                printf("X");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initGrid();

    for(int i = 0; i < DROPS; i++) {
        addDrop();
    }

    while(numDrops > 0) {
        percolate();
    }

    printGrid();

    return 0;
}