//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10  // Define the size of the grid
#define OPEN 1   // Represents an open site
#define BLOCKED 0 // Represents a blocked site

typedef struct {
    int status;          // Status of the site: OPEN or BLOCKED
    int row;            // Row index
    int col;            // Column index
} Site;

typedef struct {
    Site grid[SIZE][SIZE]; // The percolation grid
    bool **visited;         // Visited sites for DFS
} PercolationSystem;

void initializeSystem(PercolationSystem* system) {
    srand(time(0)); // Seed the random number generator
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            system->grid[i][j].status = rand() % 2; // Randomly open or close the site
            system->grid[i][j].row = i;
            system->grid[i][j].col = j;
        }
    }
    system->visited = malloc(SIZE * sizeof(bool*));
    for (int i = 0; i < SIZE; i++) {
        system->visited[i] = malloc(SIZE * sizeof(bool));
        for (int j = 0; j < SIZE; j++) {
            system->visited[i][j] = false; // Initialize visited sites
        }
    }
}

void freeSystem(PercolationSystem* system) {
    for (int i = 0; i < SIZE; i++) {
        free(system->visited[i]);
    }
    free(system->visited);
}

bool isValid(int row, int col) {
    return (row >= 0 && row < SIZE && col >= 0 && col < SIZE);
}

void printGrid(PercolationSystem* system) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", system->grid[i][j].status);
        }
        printf("\n");
    }
}

bool dfs(PercolationSystem* system, int row, int col) {
    if (!isValid(row, col) || system->visited[row][col] || system->grid[row][col].status == BLOCKED) {
        return false;
    }

    system->visited[row][col] = true; // Mark this site as visited

    // Check if it's in the last row
    if (row == SIZE - 1) {
        return true; // Percolates to the bottom
    }

    // Explore all four directions
    return dfs(system, row + 1, col) || 
           dfs(system, row - 1, col) || 
           dfs(system, row, col + 1) || 
           dfs(system, row, col - 1);
}

bool percolates(PercolationSystem* system) {
    for (int col = 0; col < SIZE; col++) {
        if (system->grid[0][col].status == OPEN) {
            // Reset visited for each dfs call
            for (int i = 0; i < SIZE; i++) {
                for (int j = 0; j < SIZE; j++) {
                    system->visited[i][j] = false;
                }
            }
            if (dfs(system, 0, col)) {
                return true; // Found a path
            }
        }
    }
    return false; // No path found
}

int main() {
    PercolationSystem system;
    initializeSystem(&system);

    printf("Percolation Grid (1=Open, 0=Blocked):\n");
    printGrid(&system);

    if (percolates(&system)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    freeSystem(&system);
    return 0;
}