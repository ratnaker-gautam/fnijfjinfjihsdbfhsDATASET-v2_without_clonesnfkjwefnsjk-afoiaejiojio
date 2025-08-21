//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10 // Define the grid size
#define OPEN 1  // Open site
#define BLOCKED 0 // Blocked site

// Structure to hold the grid state
typedef struct {
    int grid[SIZE][SIZE];
    int visited[SIZE][SIZE];
} PercolationSystem;

// Function to initialize the percolation grid
void initialize(PercolationSystem *pSys) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            pSys->grid[i][j] = rand() % 2; // Randomly assign OPEN or BLOCKED
            pSys->visited[i][j] = 0; // Reset visited for DFS
        }
    }
}

// Print the grid
void printGrid(PercolationSystem *pSys) {
    printf("Percolation Grid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", pSys->grid[i][j]);
        }
        printf("\n");
    }
}

// Depth-first search to find percolation path
int dfs(PercolationSystem *pSys, int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE || pSys->visited[x][y] || pSys->grid[x][y] == BLOCKED) {
        return 0;
    }

    pSys->visited[x][y] = 1; // Mark the current site as visited

    // If we reach the bottom row, we found a path
    if (x == SIZE - 1) {
        return 1;
    }

    // Explore neighbors (up, down, left, right)
    return dfs(pSys, x - 1, y) || dfs(pSys, x + 1, y) || dfs(pSys, x, y - 1) || dfs(pSys, x, y + 1);
}

// Check for percolation
int percolates(PercolationSystem *pSys) {
    for (int j = 0; j < SIZE; j++) {
        if (pSys->grid[0][j] == OPEN && dfs(pSys, 0, j)) {
            return 1; // Found a path from top to bottom
        }
    }
    return 0; // No path found
}

// Main function for the simulator
int main() {
    srand(time(NULL)); // Seed the random number generator

    PercolationSystem pSys;
    initialize(&pSys); // Initialize the system

    printGrid(&pSys); // Print the initial grid

    // Check for percolation and print the result
    if (percolates(&pSys)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    // Display completed state of visited sites
    printf("Visited Sites:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", pSys.visited[i][j]);
        }
        printf("\n");
    }

    return 0; // Exit the program successfully
}