//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define GRID_SIZE 20
#define OPEN 1
#define BLOCKED 0

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
} Percolation;

void initializeGrid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            p->grid[i][j] = BLOCKED; // Initially, all sites are blocked
        }
    }
}

void printGrid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (p->grid[i][j] == OPEN) {
                printf(" O ");
            } else {
                printf(" X ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

void openSite(Percolation *p, int x, int y) {
    if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) {
        p->grid[x][y] = OPEN;
    }
}

bool isConnected(Percolation *p, int x1, int y1, int x2, int y2) {
    return (x1 == x2 && y1 == y2) || 
           (x1 == x2 && abs(y1 - y2) == 1) || 
           (y1 == y2 && abs(x1 - x2) == 1);
}

bool percolates(Percolation *p) {
    // A simplified check for vertical percolation, for now
    for (int col = 0; col < GRID_SIZE; col++) {
        for (int row = 0; row < GRID_SIZE; row++) {
            if (p->grid[row][col] == OPEN && row == GRID_SIZE - 1) {
                return true; // Open site is in the last row
            }
        }
    }
    return false;
}

void randomOpenSites(Percolation *p, int sitesToOpen) {
    srand(time(NULL));
    for (int i = 0; i < sitesToOpen; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        openSite(p, x, y);
    }
}

int main() {
    Percolation p;
    initializeGrid(&p);
    
    int sitesToOpen = (GRID_SIZE * GRID_SIZE) / 2; // Open half of the grid's sites randomly
    randomOpenSites(&p, sitesToOpen);
    
    printf("Initial Grid:\n");
    printGrid(&p);
    
    if (percolates(&p)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }
    
    return 0;
}