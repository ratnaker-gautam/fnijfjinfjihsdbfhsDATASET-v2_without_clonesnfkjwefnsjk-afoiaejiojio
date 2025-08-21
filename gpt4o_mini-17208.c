//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define GRID_SIZE 30
#define PROBABILITY 0.6 // Probability of opening a site (0 to 1)

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    bool visited[GRID_SIZE][GRID_SIZE];
} PercolationGrid;

void initializeGrid(PercolationGrid *pg) {
    srand(time(NULL));
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            pg->grid[i][j] = (rand() / (double)RAND_MAX) < PROBABILITY ? 1 : 0;
            pg->visited[i][j] = false;
        }
    }
}

void printGrid(PercolationGrid *pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf(pg->grid[i][j] ? "██" : "░░");
        }
        printf("\n");
    }
}

bool isValid(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

void depthFirstSearch(PercolationGrid *pg, int x, int y) {
    if (!isValid(x, y) || pg->visited[x][y] || pg->grid[x][y] == 0) return;

    pg->visited[x][y] = true;

    // Recursively visit all adjacent cells
    depthFirstSearch(pg, x + 1, y);
    depthFirstSearch(pg, x - 1, y);
    depthFirstSearch(pg, x, y + 1);
    depthFirstSearch(pg, x, y - 1);
}

bool doesPercolate(PercolationGrid *pg) {
    for (int col = 0; col < GRID_SIZE; col++) {
        if (pg->grid[0][col] == 1 && !pg->visited[0][col]) {
            depthFirstSearch(pg, 0, col);
        }
    }

    for (int col = 0; col < GRID_SIZE; col++) {
        if (pg->visited[GRID_SIZE - 1][col]) {
            return true; // Percolates
        }
    }

    return false; // Does not percolate
}

int main() {
    PercolationGrid pg;
    initializeGrid(&pg);
    printf("Initial Percolation Grid:\n");
    printGrid(&pg);

    if (doesPercolate(&pg)) {
        printf("\nThe grid percolates!\n");
    } else {
        printf("\nThe grid does not percolate.\n");
    }

    return 0;
}