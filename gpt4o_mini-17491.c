//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define OPEN 1
#define BLOCKED 0
#define GRID_SIZE 10

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
} Percolation;

void initializeGrid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            p->grid[i][j] = BLOCKED;
        }
    }
}

void printGrid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", p->grid[i][j] == OPEN ? '.' : '#');
        }
        printf("\n");
    }
    printf("\n");
}

void randomOpenCells(Percolation *p, int numCells) {
    srand(time(NULL));
    int opened = 0;
    while (opened < numCells) {
        int randRow = rand() % GRID_SIZE;
        int randCol = rand() % GRID_SIZE;
        if (p->grid[randRow][randCol] == BLOCKED) {
            p->grid[randRow][randCol] = OPEN;
            opened++;
        }
    }
}

bool isConnected(int x1, int y1, int x2, int y2) {
    return (x1 == x2 && (y1 == y2 + 1 || y1 == y2 - 1)) ||
           (y1 == y2 && (x1 == x2 + 1 || x1 == x2 - 1));
}

bool checkPercolation(Percolation *p) {
    for (int col = 0; col < GRID_SIZE; col++) {
        if (p->grid[0][col] == OPEN) {
            for (int row = 1; row < GRID_SIZE; row++) {
                for (int currCol = 0; currCol < GRID_SIZE; currCol++) {
                    if (p->grid[row][currCol] == OPEN && isConnected(row-1, currCol, row, col)) {
                        if (row == GRID_SIZE - 1) {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

int main() {
    Percolation p;
    initializeGrid(&p);
    
    int totalCells = GRID_SIZE * GRID_SIZE;
    int cellsToOpen = totalCells / 2; // Open half of the cells
    randomOpenCells(&p, cellsToOpen);
    
    printf("Grid after opening random cells:\n");
    printGrid(&p);
    
    if (checkPercolation(&p)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }
    
    return 0;
}