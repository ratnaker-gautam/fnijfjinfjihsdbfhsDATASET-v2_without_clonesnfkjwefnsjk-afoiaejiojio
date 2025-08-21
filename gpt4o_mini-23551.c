//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10 // Size of the grid
#define OPEN 1
#define BLOCKED 0

// Struct to represent the grid
typedef struct {
    int grid[SIZE][SIZE];
} Percolation;

// Function prototypes
void initPercolation(Percolation *p);
void printGrid(Percolation *p);
void openSite(Percolation *p, int row, int col);
bool isOpen(Percolation *p, int row, int col);
bool percolates(Percolation *p);
bool dfs(Percolation *p, int row, int col, bool visited[SIZE][SIZE]);

int main() {
    srand(time(NULL));
    Percolation p;
    initPercolation(&p);

    // Randomly open sites
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (rand() % 2) { // Randomly decide to open the site (50% chance)
                openSite(&p, i, j);
            }
        }
    }

    // Print the final grid
    printGrid(&p);

    // Check for percolation
    if (percolates(&p)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}

// Initialize the percolation grid
void initPercolation(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = BLOCKED;
        }
    }
}

// Print the current state of the grid
void printGrid(Percolation *p) {
    printf("Percolation Grid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (p->grid[i][j] == OPEN) {
                printf(" O ");
            } else {
                printf(" X ");
            }
        }
        printf("\n");
    }
}

// Open a site in the grid
void openSite(Percolation *p, int row, int col) {
    if (row >= 0 && row < SIZE && col >= 0 && col < SIZE) {
        p->grid[row][col] = OPEN;
    }
}

// Check if a site is open
bool isOpen(Percolation *p, int row, int col) {
    return (row >= 0 && row < SIZE && col >= 0 && col < SIZE && p->grid[row][col] == OPEN);
}

// Check if there is a percolating path from top to bottom
bool percolates(Percolation *p) {
    bool visited[SIZE][SIZE] = {false};
    for (int j = 0; j < SIZE; j++) {
        if (isOpen(p, 0, j) && !visited[0][j]) {
            if (dfs(p, 0, j, visited)) {
                return true;
            }
        }
    }
    return false;
}

// Depth-first search to find a path from the top to the bottom
bool dfs(Percolation *p, int row, int col, bool visited[SIZE][SIZE]) {
    if (row == SIZE - 1) {
        return true; // Reached the last row
    }
    visited[row][col] = true;

    // Define possible directions: down, up, right, left
    int dRow[] = {1, -1, 0, 0};
    int dCol[] = {0, 0, 1, -1};

    for (int i = 0; i < 4; i++) {
        int newRow = row + dRow[i];
        int newCol = col + dCol[i];
        if (isOpen(p, newRow, newCol) && !visited[newRow][newCol]) {
            if (dfs(p, newRow, newCol, visited)) {
                return true;
            }
        }
    }
    return false;
}