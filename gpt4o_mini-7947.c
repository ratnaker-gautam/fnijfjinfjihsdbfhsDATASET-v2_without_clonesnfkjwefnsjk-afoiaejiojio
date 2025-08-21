//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define OPEN 1
#define BLOCKED 0

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
} PercolationGrid;

void initializeGrid(PercolationGrid *pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            pg->grid[i][j] = BLOCKED; // Set all sites to blocked
        }
    }
}

void printGrid(PercolationGrid *pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (pg->grid[i][j] == BLOCKED) {
                printf("X ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

void randomizeGrid(PercolationGrid *pg, float probability) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if ((float)rand() / RAND_MAX < probability) {
                pg->grid[i][j] = OPEN; // Mark site as open based on probability
            }
        }
    }
}

int isSafe(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

int dfs(PercolationGrid *pg, int x, int y, int visited[GRID_SIZE][GRID_SIZE]) {
    if (!isSafe(x, y) || pg->grid[x][y] == BLOCKED || visited[x][y]) {
        return 0;
    }
    
    visited[x][y] = 1; // Mark site as visited

    // Check if we have reached the bottom row
    if (x == GRID_SIZE - 1) {
        return 1;
    }

    // Explore in all four directions
    if (dfs(pg, x + 1, y, visited) ||
        dfs(pg, x - 1, y, visited) ||
        dfs(pg, x, y + 1, visited) ||
        dfs(pg, x, y - 1, visited)) {
        return 1;
    }

    return 0;
}

int percolates(PercolationGrid *pg) {
    int visited[GRID_SIZE][GRID_SIZE] = {0}; // 2D array to track visited sites
    for (int j = 0; j < GRID_SIZE; j++) { // Start from the top row
        if (pg->grid[0][j] == OPEN && !visited[0][j]) {
            if (dfs(pg, 0, j, visited)) {
                return 1; // Percolates!
            }
        }
    }
    return 0; // Does not percolate
}

int main() {
    srand(time(NULL));
    
    PercolationGrid pg;
    initializeGrid(&pg);

    float probability;
    printf("Enter the probability of a site being open (0.0 - 1.0): ");
    scanf("%f", &probability);
    
    randomizeGrid(&pg, probability);
    printGrid(&pg);

    if (percolates(&pg)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}