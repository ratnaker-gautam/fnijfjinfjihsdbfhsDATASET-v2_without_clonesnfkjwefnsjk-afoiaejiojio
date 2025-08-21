//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int grid[SIZE][SIZE];
    int siteCount; 
} Percolation;

void initializeGrid(Percolation *p) {
    p->siteCount = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = 0; // 0 indicates blocked, 1 indicates open
        }
    }
}

void displayGrid(Percolation *p) {
    printf("\nCurrent Grid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (p->grid[i][j] == 1) {
                printf(" * ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

void openSite(Percolation *p, int row, int col) {
    if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && p->grid[row][col] == 0) {
        p->grid[row][col] = 1; // Open the site
        p->siteCount++;
        printf("Opened site at (%d, %d)\n", row, col);
    } else {
        printf("Invalid site or already open at (%d, %d)\n", row, col);
    }
}

int isConnected(int row, int col, int visited[SIZE][SIZE], Percolation *p) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || visited[row][col] || p->grid[row][col] == 0) {
        return 0;
    }
    visited[row][col] = 1;
    if (row == SIZE - 1) {
        return 1; // Reached the bottom row
    }
    return isConnected(row + 1, col, visited, p) ||
           isConnected(row - 1, col, visited, p) ||
           isConnected(row, col + 1, visited, p) ||
           isConnected(row, col - 1, visited, p);
}

int percolates(Percolation *p) {
    int visited[SIZE][SIZE] = {0};
    for (int col = 0; col < SIZE; col++) {
        if (p->grid[0][col] == 1) {
            if (isConnected(0, col, visited, p)) {
                return 1; // Percolates
            }
        }
    }
    return 0; // Does not percolate
}

void simulatePercolation(Percolation *p) {
    srand(time(NULL));
    int totalSites = SIZE * SIZE;
    int randomSites = rand() % (totalSites / 2) + (totalSites / 2); // Open 50% - 100% of the sites

    for (int i = 0; i < randomSites; i++) {
        int row = rand() % SIZE;
        int col = rand() % SIZE;
        openSite(p, row, col);
    }

    displayGrid(p);
    if (percolates(p)) {
        printf("\nThe system percolates!\n");
    } else {
        printf("\nThe system does not percolate.\n");
    }
}

int main() {
    Percolation p;
    initializeGrid(&p);
    simulatePercolation(&p);
    return 0;
}