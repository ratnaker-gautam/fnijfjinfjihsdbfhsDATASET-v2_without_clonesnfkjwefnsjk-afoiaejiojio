//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10 // Size of the grid (10x10)
#define EMPTY 0
#define OPEN 1
#define BLOCKED 2
#define FULL 3

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
} PercolationSystem;

// Function prototypes
void initializeGrid(PercolationSystem *system);
void printGrid(PercolationSystem *system);
void openSite(PercolationSystem *system, int row, int col);
int isFull(PercolationSystem *system, int row, int col);
int percolates(PercolationSystem *system);
void fillTopRow(PercolationSystem *system);
void resetGrid(PercolationSystem *system);

int main() {
    srand(time(NULL)); // Seed for random number generation
    PercolationSystem system;
    initializeGrid(&system);
    
    printf("Initial Grid:\n");
    printGrid(&system);

    fillTopRow(&system);
    printf("After randomly opening some sites:\n");
    printGrid(&system);

    if (percolates(&system)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}

void initializeGrid(PercolationSystem *system) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            system->grid[i][j] = EMPTY; // Initialize all sites as EMPTY
        }
    }
}

void printGrid(PercolationSystem *system) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            char symbol;
            switch (system->grid[i][j]) {
                case EMPTY: symbol = '.'; break; // Unopened site
                case OPEN: symbol = 'O'; break;  // Open site
                case BLOCKED: symbol = '#'; break; // Blocked site
                case FULL: symbol = 'F'; break;  // Filled site
            }
            printf("%c ", symbol);
        }
        printf("\n");
    }
}

void openSite(PercolationSystem *system, int row, int col) {
    if (row >= 0 && row < GRID_SIZE && col >= 0 && col < GRID_SIZE) {
        system->grid[row][col] = OPEN; // Open the site
    }
}

int isFull(PercolationSystem *system, int row, int col) {
    return (row >= 0 && row < GRID_SIZE && 
            col >= 0 && col < GRID_SIZE && 
            system->grid[row][col] == FULL);
}

int percolates(PercolationSystem *system) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (isFull(system, GRID_SIZE - 1, j)) {
            return 1; // The system percolates
        }
    }
    return 0; // The system does not percolate
}

void fillTopRow(PercolationSystem *system) {
    int openings = rand() % (GRID_SIZE * GRID_SIZE / 2);
    
    for (int i = 0; i < openings; i++) {
        int randRow = rand() % GRID_SIZE;
        int randCol = rand() % GRID_SIZE;

        // Perform the opening if the site is not already opened
        if (system->grid[randRow][randCol] == EMPTY) {
            openSite(system, randRow, randCol);
            if (randRow == 0) {
                system->grid[randRow][randCol] = FULL; // Consider it full if it's the top row
            }
        }
    }
}