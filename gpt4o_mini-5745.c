//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 20 // Size of the grid
#define OPEN 1 // Representing an open site
#define BLOCKED 0 // Representing a blocked site

typedef struct {
    int grid[SIZE][SIZE];
    bool visited[SIZE][SIZE];
} PercolationSystem;

void initializeGrid(PercolationSystem *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = BLOCKED; // All sites start as blocked
            p->visited[i][j] = false; // No site has been visited
        }
    }
}

void printGrid(PercolationSystem *p) {
    printf("Percolation Grid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (p->grid[i][j] == OPEN) {
                printf(". "); // Open site
            } else {
                printf("# "); // Blocked site
            }
        }
        printf("\n");
    }
    printf("\n");
}

void openSite(PercolationSystem *p, int x, int y) {
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
        p->grid[x][y] = OPEN; // Open the site
    }
}

bool isOpen(PercolationSystem *p, int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE) && (p->grid[x][y] == OPEN);
}

void dfs(PercolationSystem *p, int x, int y) {
    if (!isOpen(p, x, y) || p->visited[x][y]) {
        return; // If the site is not open or already visited, return
    }
    
    p->visited[x][y] = true; // Mark the site as visited

    // Explore neighbors
    dfs(p, x + 1, y); // Down
    dfs(p, x - 1, y); // Up
    dfs(p, x, y + 1); // Right
    dfs(p, x, y - 1); // Left
}

bool doesPercolate(PercolationSystem *p) {
    for (int j = 0; j < SIZE; j++) {
        if (isOpen(p, 0, j) && !p->visited[0][j]) {
            dfs(p, 0, j); // Start DFS from the top row
        }
    }
    
    for (int j = 0; j < SIZE; j++) {
        if (p->visited[SIZE - 1][j]) {
            return true; // If any site in the bottom row is visited, it means it percolates
        }
    }
    return false; // No sites in the bottom row were reached
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    PercolationSystem p;
    initializeGrid(&p);

    // Randomly open sites
    for (int i = 0; i < SIZE * SIZE / 2; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        openSite(&p, x, y);
    }

    printGrid(&p);

    if (doesPercolate(&p)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}