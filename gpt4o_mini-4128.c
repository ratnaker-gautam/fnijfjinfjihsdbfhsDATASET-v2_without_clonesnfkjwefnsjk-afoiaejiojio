//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10 // Size of the grid
#define OPEN 1
#define BLOCKED 0

// Structure to represent the grid
typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
} PercolationGrid;

// Function to initialize the grid with blocked sites
void initializeGrid(PercolationGrid *pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            pg->grid[i][j] = BLOCKED;
        }
    }
}

// Function to open a site in the grid randomly
void randomlyOpenSites(PercolationGrid *pg, double probability) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if ((double)rand() / RAND_MAX < probability) {
                pg->grid[i][j] = OPEN;
            }
        }
    }
}

// Function to check if the cell is within the grid limits
int isValid(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

// Recursive function to find if there's a path from top to bottom
int percolate(PercolationGrid *pg, int x, int y, int visited[GRID_SIZE][GRID_SIZE]) {
    if (x == GRID_SIZE - 1) return 1; // Reached the last row
    
    visited[x][y] = 1; // Mark the site as visited

    // Explore neighbors (down, up, right, left)
    int directions[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (isValid(newX, newY) && pg->grid[newX][newY] == OPEN && !visited[newX][newY]) {
            if (percolate(pg, newX, newY, visited)) {
                return 1; // Path found
            }
        }
    }

    return 0; // No path found
}

// Function to check if the grid percolates
int doesPercolate(PercolationGrid *pg) {
    int visited[GRID_SIZE][GRID_SIZE] = {0};

    // Check all sites in the top row
    for (int j = 0; j < GRID_SIZE; j++) {
        if (pg->grid[0][j] == OPEN && !visited[0][j]) {
            if (percolate(pg, 0, j, visited)) {
                return 1; // Percolates
            }
        }
    }
    return 0; // Does not percolate
}

// Function to print the grid
void printGrid(PercolationGrid *pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", pg->grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    PercolationGrid pg;
    initializeGrid(&pg);
    
    double probability = 0.5; // Probability of sites being open
    randomlyOpenSites(&pg, probability);
    
    printf("Grid:\n");
    printGrid(&pg);
    
    if (doesPercolate(&pg)) {
        printf("The grid percolates!\n");
    } else {
        printf("The grid does not percolate.\n");
    }

    return 0;
}