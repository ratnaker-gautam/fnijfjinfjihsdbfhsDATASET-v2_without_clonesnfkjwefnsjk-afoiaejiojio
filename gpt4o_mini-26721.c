//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define OPEN 0
#define BLOCKED 1

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    int size;
} PercolationGrid;

void initializeGrid(PercolationGrid *pg);
void displayGrid(PercolationGrid *pg);
void openSite(PercolationGrid *pg, int row, int col);
int isOpen(PercolationGrid *pg, int row, int col);
int percolates(PercolationGrid *pg);
void dfs(PercolationGrid *pg, int row, int col, int *visited);

int main() {
    PercolationGrid pg;
    int rowStart, rowEnd;

    srand(time(NULL));  // Seed for random number generation
    initializeGrid(&pg);

    // Open random sites in the grid
    for (rowStart = 0; rowStart < GRID_SIZE; rowStart++) {
        for (rowEnd = 0; rowEnd < GRID_SIZE; rowEnd++) {
            if (rand() % 2 == 0) {  // 50% chance to open a site
                openSite(&pg, rowStart, rowEnd);
            }
        }
    }

    printf("Percolation Grid:\n");
    displayGrid(&pg);

    if (percolates(&pg)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }
    return 0;
}

void initializeGrid(PercolationGrid *pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            pg->grid[i][j] = BLOCKED;  // Start with all sites blocked
        }
    }
    pg->size = GRID_SIZE;
}

void displayGrid(PercolationGrid *pg) {
    for (int i = 0; i < pg->size; i++) {
        for (int j = 0; j < pg->size; j++) {
            if (pg->grid[i][j] == OPEN) {
                printf(". ");  // Open sites
            } else {
                printf("# ");  // Blocked sites
            }
        }
        printf("\n");
    }
}

void openSite(PercolationGrid *pg, int row, int col) {
    if (row >= 0 && row < GRID_SIZE && col >= 0 && col < GRID_SIZE) {
        pg->grid[row][col] = OPEN;  // Open the site
    }
}

int isOpen(PercolationGrid *pg, int row, int col) {
    if (row >= 0 && row < GRID_SIZE && col >= 0 && col < GRID_SIZE) {
        return pg->grid[row][col] == OPEN;
    }
    return 0;
}

void dfs(PercolationGrid *pg, int row, int col, int *visited) {
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE || 
        !isOpen(pg, row, col) || visited[row * GRID_SIZE + col]) {
        return;
    }
    
    visited[row * GRID_SIZE + col] = 1;  // Mark this site as visited
    
    // Perform DFS to explore neighbors
    dfs(pg, row - 1, col, visited);  // Up
    dfs(pg, row + 1, col, visited);  // Down
    dfs(pg, row, col - 1, visited);  // Left
    dfs(pg, row, col + 1, visited);  // Right
}

int percolates(PercolationGrid *pg) {
    int *visited = (int *)calloc(GRID_SIZE * GRID_SIZE, sizeof(int));

    // Start DFS from all open sites in the top row
    for (int col = 0; col < GRID_SIZE; col++) {
        if (isOpen(pg, 0, col)) {
            dfs(pg, 0, col, visited);
        }
    }

    // Check if any open site in the bottom row has been visited
    for (int col = 0; col < GRID_SIZE; col++) {
        if (isOpen(pg, GRID_SIZE - 1, col) && visited[(GRID_SIZE - 1) * GRID_SIZE + col]) {
            free(visited);
            return 1;  // System percolates
        }
    }

    free(visited);
    return 0;  // System does not percolate
}