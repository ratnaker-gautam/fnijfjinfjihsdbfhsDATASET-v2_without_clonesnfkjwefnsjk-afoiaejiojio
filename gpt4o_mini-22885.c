//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10 // Size of the grid
#define OPEN 1  // State of an open site
#define BLOCKED 0 // State of a blocked site

typedef struct {
    int grid[SIZE][SIZE]; // The percolation grid
    int topRow[SIZE]; // The top row of the grid to check percolation
    int bottomRow[SIZE]; // The bottom row of the grid to check percolation
} PercolationSystem;

// Function to initialize the grid
void initializeGrid(PercolationSystem *system) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            system->grid[i][j] = BLOCKED; // Start with all sites blocked
        }
        system->topRow[i] = 0;
        system->bottomRow[i] = 0;
    }
}

// Function to print the grid
void printGrid(PercolationSystem *system) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(system->grid[i][j] == OPEN ? " 1 " : " 0 ");
        }
        printf("\n");
    }
}

// Function to open a site in the grid
void openSite(PercolationSystem *system, int x, int y) {
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
        system->grid[x][y] = OPEN;
    }
}

// Function to check if a site can connect to the top
int isConnectedToTop(PercolationSystem *system, int x, int y) {
    return (x == 0 && system->grid[x][y] == OPEN) ||
           (x > 0 && system->grid[x][y] == OPEN && system->grid[x-1][y] == OPEN) ||
           (y > 0 && system->grid[x][y] == OPEN && system->grid[x][y-1] == OPEN) ||
           (y < SIZE - 1 && system->grid[x][y] == OPEN && system->grid[x][y+1] == OPEN) ||
           (x < SIZE - 1 && system->grid[x][y] == OPEN && system->grid[x+1][y] == OPEN);
}

// Function to check if the system percolates (i.e., there is a path from top to bottom)
int percolates(PercolationSystem *system) {
    for (int j = 0; j < SIZE; j++) {
        system->topRow[j] = isConnectedToTop(system, SIZE - 1, j);
        system->bottomRow[j] = system->grid[SIZE - 1][j];
    }

    for (int j = 0; j < SIZE; j++) {
        if (system->topRow[j] && system->bottomRow[j]) {
            return 1; // System percolates
        }
    }
    return 0; // System does not percolate
}

// Function to randomly open sites in the grid and check for percolation
void simulatePercolation(PercolationSystem *system) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (rand() % 2 == 0) { // Randomly choose to open this site
                openSite(system, i, j);
            }
        }
    }
    printGrid(system);
    printf("The system %s.\n", percolates(system) ? "percolates" : "does not percolate");
}

int main() {
    PercolationSystem system;
    initializeGrid(&system);
    
    printf("Initial grid:\n");
    printGrid(&system);
    
    printf("\nSimulating percolation...\n");
    simulatePercolation(&system);

    return 0;
}