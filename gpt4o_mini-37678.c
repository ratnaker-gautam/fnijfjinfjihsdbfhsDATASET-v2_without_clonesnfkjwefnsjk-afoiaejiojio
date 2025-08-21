//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20 // Size of the grid
#define OPEN 'O'
#define BLOCKED 'X'
#define PERCOLATE 'P'

// Structure to represent the grid
typedef struct {
    char cells[SIZE][SIZE];
    int visited[SIZE][SIZE];
    int size;
} Grid;

// Function prototypes
void initializeGrid(Grid *grid);
void printGrid(Grid *grid);
int isInBounds(int x, int y);
int percolates(Grid *grid, int x, int y);
void simulatePercolation(Grid *grid);
int dfs(Grid *grid, int x, int y);

int main() {
    Grid grid;
    srand(time(NULL));

    // Initialize and simulate percolation
    initializeGrid(&grid);
    simulatePercolation(&grid);
    
    return 0;
}

// Initialize the grid with blocked and open sites
void initializeGrid(Grid *grid) {
    grid->size = SIZE;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid->cells[i][j] = (rand() % 2) ? OPEN : BLOCKED;
            grid->visited[i][j] = 0; // Initialize visited array
        }
    }
    printGrid(grid);
}

// Print the grid
void printGrid(Grid *grid) {
    printf("Grid:\n");
    for (int i = 0; i < grid->size; i++) {
        for (int j = 0; j < grid->size; j++) {
            printf("%c ", grid->cells[i][j]);
        }
        printf("\n");
    }
}

// Check if the coordinates are within bounds
int isInBounds(int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE);
}

// Simulate percolation by examining the top row downwards
void simulatePercolation(Grid *grid) {
    int percolatesFound = 0; // Flag to check if percolation occurs
    for (int j = 0; j < SIZE; j++) {
        if (grid->cells[0][j] == OPEN && !grid->visited[0][j]) {
            if (dfs(grid, 0, j)) {
                percolatesFound = 1;
            }
        }
    }

    if (percolatesFound) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }
}

// Depth-first search to find a percolation path
int dfs(Grid *grid, int x, int y) {
    if (x == SIZE - 1) {
        // If we reach the last row, mark cells as percolating
        grid->cells[x][y] = PERCOLATE;
        return 1; 
    }
    
    grid->visited[x][y] = 1;
    
    // Check the four possible directions (down, up, right, left)
    int directions[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];
        
        if (isInBounds(newX, newY) && grid->cells[newX][newY] == OPEN && !grid->visited[newX][newY]) {
            grid->cells[newX][newY] = PERCOLATE; // Mark percolation
            if (dfs(grid, newX, newY)) {
                return 1; // Percolation found
            }
        }
    }
    
    return 0; // No percolation path
}