//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10 // Size of the grid
#define OPEN 1  // Indicates open site
#define BLOCKED 0 // Indicates blocked site

// Function prototypes
void initializeGrid(int grid[SIZE][SIZE]);
void printGrid(int grid[SIZE][SIZE]);
int percolates(int grid[SIZE][SIZE]);
int dfs(int grid[SIZE][SIZE], int x, int y, int visited[SIZE][SIZE]);

int main() {
    srand(time(NULL)); // Seed for random number generation
    int grid[SIZE][SIZE]; // Our glamorous grid to simulate percolation

    printf("Welcome to the C Percolation Simulator!\n");
    printf("Let's create a %dx%d grid and see if we can percolate!\n", SIZE, SIZE);

    // Initialize a grid with random open/block states
    initializeGrid(grid);
    printGrid(grid);

    // Check if the grid percolates
    if(percolates(grid)) {
        printf("💧 Hooray! The water percolates through the grid! 💧\n");
    } else {
        printf("🚫 Sorry! The water cannot percolate through the grid this time! 🚫\n");
    }

    return 0;
}

// Initialize the grid with random values for open or blocked
void initializeGrid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2; // Randomly assign 0 (blocked) or 1 (open)
        }
    }
}

// Print the grid to visualize the openings
void printGrid(int grid[SIZE][SIZE]) {
    printf("Grid Representation:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == OPEN) {
                printf("🌊 "); // A joyful water drop for open sites
            } else {
                printf("🪨 "); // A rock for blocked sites
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Check if the water can percolate from top to bottom
int percolates(int grid[SIZE][SIZE]) {
    int visited[SIZE][SIZE] = {0}; // Keep track of visited sites

    for (int j = 0; j < SIZE; j++) {
        if (grid[0][j] == OPEN && !visited[0][j]) { // Start from the first row
            if (dfs(grid, 0, j, visited)) { // Perform DFS
                return 1; // If we reach any bottom row, return true
            }
        }
    }
    return 0; // No percolation happened
}

// Depth-First Search to check percolation
int dfs(int grid[SIZE][SIZE], int x, int y, int visited[SIZE][SIZE]) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) return 0; // Out of bounds
    if (visited[x][y]) return 0; // Already visited
    if (grid[x][y] == BLOCKED) return 0; // Blocked

    visited[x][y] = 1; // Mark this site as visited

    if (x == SIZE - 1) return 1; // We've reached the bottom row

    // Explore adjacent sites: Down, Up, Right, Left
    if (dfs(grid, x + 1, y, visited) || dfs(grid, x - 1, y, visited) ||
        dfs(grid, x, y + 1, visited) || dfs(grid, x, y - 1, visited)) {
        return 1; // If any path works, return true!
    }

    return 0; // No path found
}