//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define OPEN 1
#define BLOCKED 0

typedef struct {
    int grid[SIZE][SIZE];
} Percolation;

void initialize(Percolation *p) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = (rand() % 2) == 0 ? OPEN : BLOCKED;
        }
    }
}

void printGrid(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (p->grid[i][j] == OPEN) {
                printf(".");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int isOpen(Percolation *p, int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return 0;
    }
    return p->grid[x][y] == OPEN;
}

int percolates(Percolation *p) {
    for (int col = 0; col < SIZE; col++) {
        if (isOpen(p, 0, col)) {
            for (int row = 0; row < SIZE; row++) {
                if (dfs(p, row, col)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

int dfs(Percolation *p, int x, int y) {
    if (x == SIZE - 1 && isOpen(p, x, y)) {
        return 1;
    }

    if (!isOpen(p, x, y)) {
        return 0;
    }

    p->grid[x][y] = BLOCKED; // Mark as visited

    // Check neighboring cells
    int foundPath = dfs(p, x + 1, y) ||   // Down
                    dfs(p, x - 1, y) ||   // Up
                    dfs(p, x, y + 1) ||   // Right
                    dfs(p, x, y - 1);     // Left

    p->grid[x][y] = OPEN; // Unmark for next attempts
    return foundPath;
}

int main() {
    Percolation p;
    initialize(&p);
    printGrid(&p);
    
    if (percolates(&p)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }
    
    return 0;
}