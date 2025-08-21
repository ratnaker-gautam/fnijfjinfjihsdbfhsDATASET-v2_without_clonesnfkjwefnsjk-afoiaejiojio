//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define OPEN 1
#define BLOCKED 0
#define INF 9999

typedef struct {
    int x, y;
} Point;

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    int visited[GRID_SIZE][GRID_SIZE];
} PercolationGrid;

void initializeGrid(PercolationGrid *pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            pg->grid[i][j] = (rand() % 10 < 4) ? OPEN : BLOCKED;  // 40% chance of being open
            pg->visited[i][j] = 0;    // Initialize visited
        }
    }
}

void printGrid(PercolationGrid *pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", pg->grid[i][j] == OPEN ? '.' : '#');
        }
        printf("\n");
    }
    printf("\n");
}

int isSafe(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

int dfs(PercolationGrid *pg, int x, int y) {
    if (x == GRID_SIZE - 1) return 1; // Reached bottom
    if (!isSafe(x, y) || pg->grid[x][y] == BLOCKED || pg->visited[x][y]) return 0;

    pg->visited[x][y] = 1; // Mark as visited

    // Explore neighbors
    Point directions[] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i].x;
        int newY = y + directions[i].y;
        if (dfs(pg, newX, newY)) {
            return 1; // Found a path to the bottom
        }
    }

    return 0; // No path found
}

int percolates(PercolationGrid *pg) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (pg->grid[0][j] == OPEN && !pg->visited[0][j]) {
            if (dfs(pg, 0, j)) {
                return 1; // System percolates
            }
        }
    }
    return 0; // System does not percolate
}

int main() {
    srand(time(NULL));
    PercolationGrid pg;

    initializeGrid(&pg);
    printf("Generated Percolation Grid:\n");
    printGrid(&pg);

    if (percolates(&pg)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}