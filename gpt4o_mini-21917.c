//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int grid[SIZE][SIZE];
    bool filled[SIZE][SIZE];
} PercolationGrid;

void initializeGrid(PercolationGrid *pg);
void openSite(PercolationGrid *pg, int row, int col);
bool isOpen(PercolationGrid *pg, int row, int col);
void printGrid(PercolationGrid *pg);
bool percolates(PercolationGrid *pg);
int explore(int row, int col, PercolationGrid *pg);
bool isValid(int row, int col);

int main() {
    srand(time(NULL));
    PercolationGrid pg;
    initializeGrid(&pg);

    int openCount = 0;
    int totalSites = SIZE * SIZE;

    while (openCount < totalSites && !percolates(&pg)) {
        int row = rand() % SIZE;
        int col = rand() % SIZE;

        if (!isOpen(&pg, row, col)) {
            openSite(&pg, row, col);
            openCount++;
            printf("Opened site (%d, %d)\n", row, col);
            printGrid(&pg);
        }
    }

    if (percolates(&pg)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}

void initializeGrid(PercolationGrid *pg) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            pg->grid[i][j] = 0; // All sites are blocked initially
            pg->filled[i][j] = false;
        }
    }
}

void openSite(PercolationGrid *pg, int row, int col) {
    pg->grid[row][col] = 1; // Open the site
}

bool isOpen(PercolationGrid *pg, int row, int col) {
    return pg->grid[row][col] == 1;
}

void printGrid(PercolationGrid *pg) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", pg->grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool percolates(PercolationGrid *pg) {
    for (int col = 0; col < SIZE; col++) {
        if (isOpen(pg, 0, col)) {
            explore(0, col, pg);
        }
    }
    
    for (int col = 0; col < SIZE; col++) {
        if (pg->filled[SIZE - 1][col]) {
            return true;
        }
    }

    return false;
}

int explore(int row, int col, PercolationGrid *pg) {
    if (!isValid(row, col) || !isOpen(pg, row, col) || pg->filled[row][col]) {
        return 0;
    }

    pg->filled[row][col] = true; // Mark site as filled

    // Explore neighbors
    explore(row + 1, col, pg);
    explore(row - 1, col, pg);
    explore(row, col + 1, pg);
    explore(row, col - 1, pg);

    return 1;
}

bool isValid(int row, int col) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE;
}