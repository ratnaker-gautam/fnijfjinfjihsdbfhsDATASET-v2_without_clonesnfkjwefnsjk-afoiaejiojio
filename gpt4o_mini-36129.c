//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define OPEN 'O'
#define BLOCKED 'X'

// Function Prototypes
void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]);
void displayGrid(char grid[GRID_SIZE][GRID_SIZE]);
void openSite(char grid[GRID_SIZE][GRID_SIZE], int row, int col);
int isPercolating(char grid[GRID_SIZE][GRID_SIZE]);

int main() {
    char grid[GRID_SIZE][GRID_SIZE];
    int row, col, iterations;
    
    srand(time(NULL));

    // Initialize the grid to be blocked
    initializeGrid(grid);
    
    printf("Welcome to the Percolation Simulator!\n");
    printf("Let's create a percolation grid of size %dx%d\n", GRID_SIZE, GRID_SIZE);
    
    // Randomly open sites in the grid
    for(iterations = 0; iterations < 30; iterations++) {
        row = rand() % GRID_SIZE;
        col = rand() % GRID_SIZE;
        openSite(grid, row, col);
        displayGrid(grid);
        
        if(isPercolating(grid)) {
            printf("The grid is percolating!\n");
            break;
        }
    }
    
    if (!isPercolating(grid)) {
        printf("The grid did not percolate after %d open sites.\n", iterations);
    }

    return 0;
}

// Function to initialize the grid
void initializeGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    for(int i = 0; i < GRID_SIZE; i++) {
        for(int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = BLOCKED; // All sites are initially blocked
        }
    }
}

// Function to display the grid
void displayGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    printf("\nCurrent Grid State:\n");
    for(int i = 0; i < GRID_SIZE; i++) {
        for(int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to open a site
void openSite(char grid[GRID_SIZE][GRID_SIZE], int row, int col) {
    if(grid[row][col] == BLOCKED) {
        grid[row][col] = OPEN;
        printf("Opened site (%d, %d)\n", row, col);
    }
}

// Utility functions to check for percolation
int isPercolating(char grid[GRID_SIZE][GRID_SIZE]) {
    for(int j = 0; j < GRID_SIZE; j++) {
        if (grid[0][j] == OPEN && exploreColumn(grid, 0, j)) {
            return 1; // The grid percolates
        }
    }
    return 0; // The grid does not percolate
}

int exploreColumn(char grid[GRID_SIZE][GRID_SIZE], int row, int col) {
    if (row >= GRID_SIZE || col < 0 || col >= GRID_SIZE || grid[row][col] == BLOCKED) {
        return 0; // Out of bounds or blocked
    }
    
    if (row == GRID_SIZE - 1) {
        return 1; // Reached the last row
    }

    grid[row][col] = BLOCKED; // Mark as visited

    // Explore down, left, right
    int down = exploreColumn(grid, row + 1, col);
    int left = exploreColumn(grid, row + 1, col - 1);
    int right = exploreColumn(grid, row + 1, col + 1);
    
    return down || left || right;
}