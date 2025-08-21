//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int grid[SIZE][SIZE];
    bool visited[SIZE][SIZE];
} Percolation;

void initializeGrid(Percolation *perc);
void openSite(Percolation *perc, int row, int col);
void printGrid(Percolation *perc);
bool isOpen(Percolation *perc, int row, int col);
bool isFull(Percolation *perc, int row, int col);
bool percolates(Percolation *perc);
void depthFirstSearch(Percolation *perc, int row, int col);

// Main function
int main() {
    srand(time(0));
    Percolation perc;
    initializeGrid(&perc);
    
    // Randomly open sites
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (rand() % 100 < 50) // 50% chance to open each site
                openSite(&perc, i, j);
        }
    }

    printGrid(&perc);

    if (percolates(&perc))
        printf("The system percolates!\n");
    else
        printf("The system does not percolate.\n");

    return 0;
}

// Initialization: Set all sites to blocked
void initializeGrid(Percolation *perc) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            perc->grid[i][j] = 0; // Blocked
}

// Open the site at (row, col)
void openSite(Percolation *perc, int row, int col) {
    if (row >= 0 && row < SIZE && col >= 0 && col < SIZE) {
        perc->grid[row][col] = 1; // Opened site
    }
}

// Print current state of the grid
void printGrid(Percolation *perc) {
    printf("Current Percolation Grid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", perc->grid[i][j]);
        }
        printf("\n");
    }
}

// Check if a site is open
bool isOpen(Percolation *perc, int row, int col) {
    return perc->grid[row][col] == 1;
}

// Perform DFS to check for full sites
void depthFirstSearch(Percolation *perc, int row, int col) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
        return;
    if (perc->visited[row][col] || !isOpen(perc, row, col))
        return;

    perc->visited[row][col] = true;

    depthFirstSearch(perc, row - 1, col); // Up
    depthFirstSearch(perc, row + 1, col); // Down
    depthFirstSearch(perc, row, col - 1); // Left
    depthFirstSearch(perc, row, col + 1); // Right
}

// Check if the system percolates
bool percolates(Percolation *perc) {
    // Reset visited array
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            perc->visited[i][j] = false;
    
    // Start DFS from open sites in the first row
    for (int j = 0; j < SIZE; j++) {
        if (isOpen(perc, 0, j)) {
            depthFirstSearch(perc, 0, j);
        }
    }

    // Check if there is an open site in the last row that is visited
    for (int j = 0; j < SIZE; j++) {
        if (perc->visited[SIZE - 1][j]) {
            return true;
        }
    }
    return false;
}