//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define OPEN 0
#define BLOCKED 1

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    int visited[GRID_SIZE][GRID_SIZE];
    int percolates;
} Percolation;

void initializeGrid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            p->grid[i][j] = rand() % 2; // Randomly open or blocked
            p->visited[i][j] = 0; // Mark all as unvisited
        }
    }
    p->percolates = 0;
}

void printGrid(Percolation *p) {
    printf("Current Percolation Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (p->grid[i][j] == OPEN) {
                printf(" . ");
            } else {
                printf(" # ");
            }
        }
        printf("\n");
    }
}

int isValid(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

void dfs(Percolation *p, int x, int y) {
    if (!isValid(x, y) || p->grid[x][y] == BLOCKED || p->visited[x][y]) {
        return;
    }
    p->visited[x][y] = 1;

    // Check if we reached the bottom row
    if (x == GRID_SIZE - 1) {
        p->percolates = 1;
    }

    // Explore all four directions
    dfs(p, x + 1, y); // Down
    dfs(p, x - 1, y); // Up
    dfs(p, x, y + 1); // Right
    dfs(p, x, y - 1); // Left
}

void checkPercolation(Percolation *p) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (p->grid[0][j] == OPEN && !p->visited[0][j]) {
            dfs(p, 0, j);
        }
    }
}

int main() {
    srand(time(NULL));
    Percolation p;
    initializeGrid(&p);
    printGrid(&p);
    
    checkPercolation(&p);

    if (p.percolates) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}