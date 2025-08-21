//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define OPEN 1
#define BLOCKED 0

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
} PercolationSystem;

void initializeGrid(PercolationSystem* ps) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            ps->grid[i][j] = BLOCKED;  // Start with all cells blocked
        }
    }
}

void printGrid(PercolationSystem* ps) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", ps->grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void openRandomCells(PercolationSystem* ps, int numCells) {
    srand(time(NULL));
    for (int i = 0; i < numCells; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        ps->grid[x][y] = OPEN;
    }
}

Point* getNeighbors(Point p) {
    Point* neighbors = (Point*)malloc(4 * sizeof(Point));
    
    neighbors[0] = (Point){ p.x - 1, p.y }; // Up
    neighbors[1] = (Point){ p.x + 1, p.y }; // Down
    neighbors[2] = (Point){ p.x, p.y - 1 }; // Left
    neighbors[3] = (Point){ p.x, p.y + 1 }; // Right

    return neighbors;
}

int isValid(Point p) {
    return p.x >= 0 && p.x < GRID_SIZE && p.y >= 0 && p.y < GRID_SIZE;
}

int checkPercolation(PercolationSystem* ps) {
    for (int j = 0; j < GRID_SIZE; j++) {
        Point start = {0, j};
        if (ps->grid[start.x][start.y] == OPEN) {
            if (dfs(ps, start)) {
                return 1; // Found a path to the bottom
            }
        }
    }
    return 0; // No percolation found
}

int dfs(PercolationSystem* ps, Point p) {
    if (p.x == GRID_SIZE - 1) {
        return 1; // Reached the bottom
    }

    if (!isValid(p) || ps->grid[p.x][p.y] != OPEN) {
        return 0; // Not valid or not open
    }

    ps->grid[p.x][p.y] = -1; // Mark cell as visited

    Point* neighbors = getNeighbors(p);
    int percolates = 0;

    for (int i = 0; i < 4; i++) {
        if (dfs(ps, neighbors[i])) {
            percolates = 1; // We found a path to the bottom!
            break;
        }
    }

    ps->grid[p.x][p.y] = OPEN; // Unmark after visiting
    free(neighbors);
    return percolates;
}

int main() {
    PercolationSystem ps;
    initializeGrid(&ps);

    printf("Initial Grid:\n");
    printGrid(&ps);

    int numberOfCellsToOpen = 30;
    openRandomCells(&ps, numberOfCellsToOpen);

    printf("Grid after opening %d random cells:\n", numberOfCellsToOpen);
    printGrid(&ps);

    if (checkPercolation(&ps)) {
        printf("Hooray! The system percolates! 😊\n");
    } else {
        printf("Oh no! The system does not percolate. 😞\n");
    }

    return 0;
}