//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define OPEN 1
#define BLOCKED 0

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
} Percolation;

void initializeGrid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            p->grid[i][j] = BLOCKED;  // Initialize all sites as blocked
        }
    }
}

void printGrid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (p->grid[i][j] == OPEN) {
                printf(" O ");
            } else {
                printf(" X ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

void randomizeGrid(Percolation *p, float probability) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            float rand_value = (float)rand() / RAND_MAX;
            if (rand_value < probability) {
                p->grid[i][j] = OPEN;
            } else {
                p->grid[i][j] = BLOCKED;
            }
        }
    }
}

int isInBounds(int x, int y) {
    return x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE;
}

int dfs(Percolation *p, int x, int y, int visited[GRID_SIZE][GRID_SIZE]) {
    if (!isInBounds(x, y) || p->grid[x][y] == BLOCKED || visited[x][y]) {
        return 0;
    }
    
    if (x == GRID_SIZE - 1) {
        return 1;  // Reached the bottom
    }

    visited[x][y] = 1;  // Mark this cell as visited

    // Explore neighbors
    return dfs(p, x + 1, y, visited) || 
           dfs(p, x - 1, y, visited) || 
           dfs(p, x, y + 1, visited) || 
           dfs(p, x, y - 1, visited);
}

int doesPercolate(Percolation *p) {
    int visited[GRID_SIZE][GRID_SIZE] = {0};

    for (int j = 0; j < GRID_SIZE; j++) {
        if (p->grid[0][j] == OPEN) {
            if (dfs(p, 0, j, visited)) {
                return 1;  // Found a path from top to bottom
            }
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    Percolation percolation;
    initializeGrid(&percolation);

    float probability = 0.5;  // Probability to open a site
    randomizeGrid(&percolation, probability);

    printf("The Percolation Grid (O = Open, X = Blocked):\n");
    printGrid(&percolation);

    if (doesPercolate(&percolation)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate!\n");
    }

    return 0;
}