//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 20 // Size of the grid
#define OPEN 1
#define BLOCKED 0

int grid[N][N];
int visited[N][N];

// Function prototypes
void initializeGrid();
void openSites(int num);
bool percolates();
void dfs(int x, int y);
void printGrid();

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Initialize the grid
    initializeGrid();

    // Open a number of random sites
    int sitesToOpen = N * N * 0.55; // Open 55% of the sites
    openSites(sitesToOpen);

    // Print the grid
    printGrid();

    // Check if the system percolates
    if (percolates()) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}

// Initialize the grid with all sites blocked
void initializeGrid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = BLOCKED;
            visited[i][j] = 0; // No sites visited
        }
    }
}

// Open a given number of random sites in the grid
void openSites(int num) {
    for (int i = 0; i < num; i++) {
        int x = rand() % N;
        int y = rand() % N;
        grid[x][y] = OPEN; // Open the site
    }
}

// Depth-First Search to check connectivity
void dfs(int x, int y) {
    if (x < 0 || x >= N || y < 0 || y >= N || visited[x][y] || grid[x][y] == BLOCKED) {
        return; // Out of bounds or already visited or blocked
    }
    visited[x][y] = 1; // Mark the site as visited

    // Explore neighboring sites (up, down, left, right)
    dfs(x - 1, y); // up
    dfs(x + 1, y); // down
    dfs(x, y - 1); // left
    dfs(x, y + 1); // right
}

// Check if there is a path from the top row to the bottom row
bool percolates() {
    for (int y = 0; y < N; y++) {
        if (grid[0][y] == OPEN && !visited[0][y]) {
            dfs(0, y);
        }
    }
    
    // Check if any site in the bottom row is connected
    for (int y = 0; y < N; y++) {
        if (visited[N-1][y]) {
            return true; // Found a path
        }
    }
    
    return false; // No path was found
}

// Print the grid to the console
void printGrid() {
    printf("Grid Representation (0: Blocked, 1: Open):\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}