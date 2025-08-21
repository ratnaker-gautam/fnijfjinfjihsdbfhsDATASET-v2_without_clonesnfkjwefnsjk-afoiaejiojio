//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10  // Grid size
#define OPEN 1        // Site is open
#define BLOCKED 0     // Site is blocked
#define TRUE 1
#define FALSE 0

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
} Grid;

void initializeGrid(Grid *g) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            g->grid[i][j] = BLOCKED;  // Initialize all sites as blocked
        }
    }
}

void printGrid(Grid *g) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", g->grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void openSite(Grid *g, int x, int y) {
    if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) {
        g->grid[x][y] = OPEN;
    }
}

int isOpen(Grid *g, int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) ? g->grid[x][y] == OPEN : FALSE;
}

int hasPercolation(Grid *g) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (g->grid[0][j] == OPEN) {  // Start from the top row
            if (checkPath(g, 0, j)) {
                return TRUE;  // Path to the bottom row found
            }
        }
    }
    return FALSE;  // No path to the bottom row
}

int checkPath(Grid *g, int x, int y) {
    if (x == GRID_SIZE - 1) return TRUE;  // Reached the bottom
    if (!isOpen(g, x, y)) return FALSE;   // Not an open site

    // Mark the site as visited
    g->grid[x][y] = -1;  // Marking visited

    // Check all four directions
    int foundPath = checkPath(g, x + 1, y) ||  // down
                    checkPath(g, x - 1, y) ||  // up
                    checkPath(g, x, y + 1) ||  // right
                    checkPath(g, x, y - 1);    // left

    g->grid[x][y] = OPEN;  // Restore to open after visit
    return foundPath;
}

void simulatePercolation(Grid *g, float openProbability) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if ((float)rand() / RAND_MAX <= openProbability) {
                openSite(g, i, j);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    
    Grid g;
    initializeGrid(&g);
    
    float openProbability = 0.6;  // Adjust the probability here
    simulatePercolation(&g, openProbability);
    
    printf("Grid:\n");
    printGrid(&g);
    
    if (hasPercolation(&g)) {
        printf("The system percolates.\n");
    } else {
        printf("The system does not percolate.\n");
    }
    
    return 0;
}