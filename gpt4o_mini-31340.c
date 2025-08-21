//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define OPEN 1
#define BLOCKED 0

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    int visited[GRID_SIZE][GRID_SIZE];
} Percolation;

void initializeGrid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            p->grid[i][j] = rand() % 2; // Randomly assign open or blocked
            p->visited[i][j] = 0; // Mark as unvisited
        }
    }
}

void printGrid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", p->grid[i][j]);
        }
        printf("\n");
    }
}

int isValid(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

void depthFirstSearch(Percolation *p, int x, int y) {
    if (!isValid(x, y) || p->visited[x][y] || p->grid[x][y] == BLOCKED) {
        return;
    }
    
    p->visited[x][y] = 1; // Mark as visited
    // Explore adjacent cells
    depthFirstSearch(p, x - 1, y);
    depthFirstSearch(p, x + 1, y);
    depthFirstSearch(p, x, y - 1);
    depthFirstSearch(p, x, y + 1);
}

int checkPercolation(Percolation *p) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (p->grid[0][j] == OPEN && !p->visited[0][j]) {
            depthFirstSearch(p, 0, j);
        }
    }
    
    for (int j = 0; j < GRID_SIZE; j++) {
        if (p->visited[GRID_SIZE - 1][j]) {
            return 1; // Percolates
        }
    }
    return 0; // Does not percolate
}

void resetVisited(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            p->visited[i][j] = 0; // Reset visited flags
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Percolation p;

    initializeGrid(&p);

    printf("Initial Grid:\n");
    printGrid(&p);

    resetVisited(&p);
    int percolates = checkPercolation(&p);
    
    if (percolates) {
        printf("The fluid percolates through the grid!\n");
    } else {
        printf("The fluid does not percolate through the grid.\n");
    }

    return 0;
}