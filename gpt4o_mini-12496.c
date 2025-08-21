//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 10 // Size of the grid (10x10)
#define OPEN 1  // Open site
#define BLOCKED 0 // Blocked site

// Structure representing the grid
typedef struct {
    int grid[SIZE][SIZE];
} PercolationGrid;

// Function prototypes
void initializeGrid(PercolationGrid *pg);
void printGrid(const PercolationGrid *pg);
void openSite(PercolationGrid *pg, int row, int col);
bool isSiteOpen(const PercolationGrid *pg, int row, int col);
bool percolates(const PercolationGrid *pg);
int findRoot(int *parent, int i);
void unionSites(int *parent, int *rank, int x, int y);
void connectSites(PercolationGrid *pg, int row, int col);
void generateRandomPerc(PercolationGrid *pg, float probability);
void displayResult(const PercolationGrid *pg);

int main() {
    srand(time(NULL)); // Seed for random number generation
    PercolationGrid pg;

    initializeGrid(&pg);
    float probability = 0.65; // Probability threshold for opening sites
    generateRandomPerc(&pg, probability);

    printGrid(&pg);
    displayResult(&pg);

    return 0;
}

// Initialize the grid to BLOCKED
void initializeGrid(PercolationGrid *pg) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            pg->grid[i][j] = BLOCKED;
        }
    }
}

// Print the grid to the console
void printGrid(const PercolationGrid *pg) {
    printf("Grid (1=Open, 0=Blocked):\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", pg->grid[i][j]);
        }
        printf("\n");
    }
}

// Function to open a site
void openSite(PercolationGrid *pg, int row, int col) {
    if (row >= 0 && row < SIZE && col >= 0 && col < SIZE) {
        pg->grid[row][col] = OPEN;
    }
}

// Check if a site is open
bool isSiteOpen(const PercolationGrid *pg, int row, int col) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE && pg->grid[row][col] == OPEN;
}

// Function to check percolation using DFS
bool dfs(PercolationGrid *pg, bool visited[SIZE][SIZE], int row, int col) {
    if (row == SIZE - 1) return true; // Reached the last row
    if (!isSiteOpen(pg, row, col) || visited[row][col]) return false;

    visited[row][col] = true;
    
    // Check adjacent sites
    if (dfs(pg, visited, row + 1, col) || // Down
        dfs(pg, visited, row - 1, col) || // Up
        dfs(pg, visited, row, col + 1) || // Right
        dfs(pg, visited, row, col - 1))   // Left
        return true;

    return false;
}

// Check if the system percolates
bool percolates(const PercolationGrid *pg) {
    bool visited[SIZE][SIZE] = {false};
    for (int col = 0; col < SIZE; col++) {
        if (isSiteOpen(pg, 0, col) && dfs(pg, visited, 0, col)) {
            return true; // If any DFS traversal reaches the last row
        }
    }
    return false;
}

// Generate random open sites based on probability
void generateRandomPerc(PercolationGrid *pg, float probability) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (((float)rand() / RAND_MAX) < probability) {
                openSite(pg, i, j);
            }
        }
    }
}

// Display the result of percolation
void displayResult(const PercolationGrid *pg) {
    if (percolates(pg)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }
}