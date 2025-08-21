//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define OPEN 1
#define BLOCKED 0
#define SIZE 20

typedef struct {
    int grid[SIZE][SIZE];
    int visit[SIZE][SIZE];
    int size;
} Percolation;

void initializePercolation(Percolation *p) {
    p->size = SIZE;
    for (int i = 0; i < p->size; i++) {
        for (int j = 0; j < p->size; j++) {
            p->grid[i][j] = (rand() % 2); // Randomly assign OPEN or BLOCKED
            p->visit[i][j] = 0; // Initialize visit array
        }
    }
}

void printGrid(Percolation *p) {
    for (int i = 0; i < p->size; i++) {
        for (int j = 0; j < p->size; j++) {
            printf("%d ", p->grid[i][j]);
        }
        printf("\n");
    }
}

int isValid(int x, int y, Percolation *p) {
    return (x >= 0 && x < p->size && y >= 0 && y < p->size);
}

int dfs(Percolation *p, int x, int y) {
    if (!isValid(x, y, p) || p->grid[x][y] == BLOCKED || p->visit[x][y]) {
        return 0;
    }
    
    p->visit[x][y] = 1; // Mark the cell as visited

    // If we reach the bottom row, the system percolates
    if (x == p->size - 1) {
        return 1;
    }

    // Check all four directions
    return dfs(p, x + 1, y) ||
           dfs(p, x - 1, y) ||
           dfs(p, x, y + 1) ||
           dfs(p, x, y - 1);
}

int percolates(Percolation *p) {
    // Check for each cell in the top row for the possibility of percolation
    for (int j = 0; j < p->size; j++) {
        if (p->grid[0][j] == OPEN && dfs(p, 0, j)) {
            return 1; // Percolates if any path reaching the bottom is found
        }
    }
    return 0;
}

void resetVisits(Percolation *p) {
    for (int i = 0; i < p->size; i++) {
        for (int j = 0; j < p->size; j++) {
            p->visit[i][j] = 0; // Reset visit array for the next check
        }
    }
}

int main() {
    srand(time(NULL));
    
    Percolation p;
    initializePercolation(&p);

    printf("Generated Percolation Grid (%dx%d):\n", SIZE, SIZE);
    printGrid(&p);

    resetVisits(&p);
    
    if (percolates(&p)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}