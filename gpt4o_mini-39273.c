//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 20 // Defines a size for the grid
#define OPEN 1  // Open site
#define BLOCKED 0 // Blocked site

typedef struct {
    int grid[SIZE][SIZE];
    bool visited[SIZE][SIZE];
} Percolation;

void initializeGrid(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = BLOCKED;
            p->visited[i][j] = false;
        }
    }
}

void printGrid(const Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", p->grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void generateRandomGrid(Percolation *p, double probability) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((double)rand() / RAND_MAX < probability) {
                p->grid[i][j] = OPEN;
            } else {
                p->grid[i][j] = BLOCKED;
            }
        }
    }
}

bool isValid(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

void dfs(Percolation *p, int x, int y) {
    if (!isValid(x, y) || p->visited[x][y] || p->grid[x][y] == BLOCKED) {
        return;
    }
    p->visited[x][y] = true;

    // Explore neighbors
    dfs(p, x + 1, y); // Down
    dfs(p, x - 1, y); // Up
    dfs(p, x, y + 1); // Right
    dfs(p, x, y - 1); // Left
}

bool percolates(Percolation *p) {
    for (int j = 0; j < SIZE; j++) {
        if (p->grid[0][j] == OPEN && !p->visited[0][j]) {
            dfs(p, 0, j);
        }
    }
    for (int j = 0; j < SIZE; j++) {
        if (p->visited[SIZE - 1][j]) {
            return true; // If we reach the last row
        }
    }
    return false;
}

int main() {
    Percolation p;
    initializeGrid(&p);

    double probability = 0.6; // Probability of opening a site
    generateRandomGrid(&p, probability);
    
    printf("Generated Percolation Grid (1 = Open, 0 = Blocked):\n");
    printGrid(&p);
    
    if (percolates(&p)) {
        printf("The system percolates.\n");
    } else {
        printf("The system does not percolate.\n");
    }
    
    return 0;
}