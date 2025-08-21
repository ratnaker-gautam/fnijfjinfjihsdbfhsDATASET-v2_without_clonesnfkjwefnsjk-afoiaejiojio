//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define GRID_SIZE 30
#define FULL 2
#define OPEN 1
#define BLOCKED 0

// Structure to represent the Cyberpunk grid
typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
} PercolationGrid;

void initializeGrid(PercolationGrid *pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            pg->grid[i][j] = BLOCKED; // start with all cells blocked
        }
    }
}

void displayGrid(PercolationGrid pg) {
    printf("\nCyberpunk Percolation Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (pg.grid[i][j] == BLOCKED) {
                printf("██");
            } else if (pg.grid[i][j] == OPEN) {
                printf("  ");
            } else {
                printf("~~");
            }
        }
        printf("\n");
    }
}

void openSite(PercolationGrid *pg, int row, int col) {
    if (row >= 0 && row < GRID_SIZE && col >= 0 && col < GRID_SIZE) {
        pg->grid[row][col] = OPEN; // open the site
    }
}

bool isFull(PercolationGrid pg, int row, int col) {
    return pg.grid[row][col] == FULL;
}

bool percolates(PercolationGrid pg) {
    for (int col = 0; col < GRID_SIZE; col++) {
        if (pg.grid[0][col] == FULL) {
            return true;
        }
    }
    return false;
}

void updateGrid(PercolationGrid *pg) {
    for (int col = 0; col < GRID_SIZE; col++) {
        if (pg->grid[GRID_SIZE - 1][col] == OPEN) {
            for (int row = GRID_SIZE - 2; row >= 0; row--) {
                if (pg->grid[row][col] == OPEN) {
                    pg->grid[row][col] = FULL; // full as it connects to the bottom
                }
            }
        }
    }
}

void randomOpenSites(PercolationGrid *pg, int numSites) {
    srand(time(NULL));
    for (int n = 0; n < numSites; n++) {
        int row = rand() % GRID_SIZE;
        int col = rand() % GRID_SIZE;
        openSite(pg, row, col);
    }
}

int main() {
    PercolationGrid pg;
    initializeGrid(&pg);

    int numSitesToOpen = 200; // cyber hacking plan
    randomOpenSites(&pg, numSitesToOpen);
    
    updateGrid(&pg);
    
    displayGrid(pg);
    
    if (percolates(pg)) {
        printf("\nThe grid is percolating! The flow of information is unstoppable! 🔥\n");
    } else {
        printf("\nThe grid isn't percolating. Information is blocked! 🚧\n");
    }

    return 0;
}