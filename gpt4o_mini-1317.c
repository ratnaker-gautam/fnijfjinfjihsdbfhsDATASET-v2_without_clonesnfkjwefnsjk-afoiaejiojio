//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define GRID_SIZE 10
#define OPEN 'O'
#define BLOCKED 'X'

typedef struct {
    int x, y;
} Point;

typedef struct {
    char grid[GRID_SIZE][GRID_SIZE];
    bool visited[GRID_SIZE][GRID_SIZE];
} PercolationGrid;

// Function declarations
void initializeGrid(PercolationGrid *pGrid);
void printGrid(const PercolationGrid *pGrid);
bool percolates(PercolationGrid *pGrid);
bool dfs(PercolationGrid *pGrid, int x, int y);

int main() {
    srand(time(NULL));
    PercolationGrid pGrid;
    
    initializeGrid(&pGrid);
    printGrid(&pGrid);
    
    if (percolates(&pGrid)) {
        printf("There is percolation in the grid.\n");
    } else {
        printf("There is no percolation in the grid.\n");
    }

    return 0;
}

void initializeGrid(PercolationGrid *pGrid) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            pGrid->grid[i][j] = (rand() % 2) ? OPEN : BLOCKED; // Randomly assign open or blocked
            pGrid->visited[i][j] = false; // Initialize visited as false
        }
    }
}

void printGrid(const PercolationGrid *pGrid) {
    printf("Grid Layout:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", pGrid->grid[i][j]);
        }
        printf("\n");
    }
}

bool percolates(PercolationGrid *pGrid) {
    // Start DFS from each open cell in the top row
    for (int j = 0; j < GRID_SIZE; j++) {
        if (pGrid->grid[0][j] == OPEN && !pGrid->visited[0][j]) {
            if (dfs(pGrid, 0, j)) {
                return true;
            }
        }
    }
    return false;
}

bool dfs(PercolationGrid *pGrid, int x, int y) {
    if (x < 0 || y < 0 || x >= GRID_SIZE || y >= GRID_SIZE) {
        return false; // Out of bounds
    }
    if (pGrid->visited[x][y] || pGrid->grid[x][y] == BLOCKED) {
        return false; // Already visited or blocked
    }
    if (x == GRID_SIZE - 1) {
        return true; // Reached the bottom row
    }

    pGrid->visited[x][y] = true; // Mark as visited

    // Move in all four possible directions
    if (dfs(pGrid, x + 1, y) ||     // Down
        dfs(pGrid, x - 1, y) ||     // Up
        dfs(pGrid, x, y + 1) ||     // Right
        dfs(pGrid, x, y - 1)) {     // Left
        return true;
    }

    return false; // No path found
}