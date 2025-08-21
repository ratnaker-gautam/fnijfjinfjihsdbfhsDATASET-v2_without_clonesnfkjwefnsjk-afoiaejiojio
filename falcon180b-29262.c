//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define GRID_SIZE 10
#define NUM_ROWS GRID_SIZE
#define NUM_COLS GRID_SIZE
#define NUM_CELLS (NUM_ROWS * NUM_COLS)
#define NUM_NEIGHBORS 4
#define NUM_ITERATIONS 100
#define DROP_PROBABILITY 0.5
#define DEBUG_MODE 0

enum CellState {
    DRY = 0,
    WET = 1
};

struct Cell {
    enum CellState state;
    int numNeighbors;
    int row;
    int col;
};

void initializeGrid(struct Cell grid[NUM_CELLS]) {
    for (int i = 0; i < NUM_CELLS; i++) {
        grid[i].state = DRY;
        grid[i].numNeighbors = 0;
    }
}

void printGrid(struct Cell grid[NUM_CELLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%d ", grid[i * NUM_COLS + j].state);
        }
        printf("\n");
    }
}

int getNumWetNeighbors(struct Cell grid[NUM_CELLS], int row, int col) {
    int numWetNeighbors = 0;
    for (int i = 0; i < NUM_NEIGHBORS; i++) {
        int neighborRow = row + rand() % 2 - 1;
        int neighborCol = col + rand() % 2 - 1;
        if (neighborRow >= 0 && neighborRow < NUM_ROWS && neighborCol >= 0 && neighborCol < NUM_COLS) {
            if (grid[neighborRow * NUM_COLS + neighborCol].state == WET) {
                numWetNeighbors++;
            }
        }
    }
    return numWetNeighbors;
}

void percolate(struct Cell grid[NUM_CELLS]) {
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        for (int row = 0; row < NUM_ROWS; row++) {
            for (int col = 0; col < NUM_COLS; col++) {
                int numWetNeighbors = getNumWetNeighbors(grid, row, col);
                if (grid[row * NUM_COLS + col].state == DRY && numWetNeighbors > 0) {
                    grid[row * NUM_COLS + col].state = WET;
                    grid[row * NUM_COLS + col].numNeighbors = numWetNeighbors;
                } else if (grid[row * NUM_COLS + col].state == WET) {
                    grid[row * NUM_COLS + col].numNeighbors = numWetNeighbors;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    struct Cell grid[NUM_CELLS];
    initializeGrid(grid);
    percolate(grid);
    printGrid(grid);
    return 0;
}