//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20

typedef struct {
    int grid[SIZE][SIZE];
    int opened;
} Percolation;

void initPercolation(Percolation* p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = 0; // Initialize with all blocked
        }
    }
    p->opened = 0;
}

void openSite(Percolation* p, int x, int y) {
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && p->grid[x][y] == 0) {
        p->grid[x][y] = 1; // Open the site
        p->opened++;
    }
}

int isOpen(Percolation* p, int x, int y) {
    return p->grid[x][y] == 1;
}

int isFull(Percolation* p, int x, int y) {
    return x == 0 && isOpen(p, x, y); // Check if the site is in the first row and open
}

void printGrid(Percolation* p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", p->grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void simulatePercolation(Percolation* p, double probability) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((double)rand() / RAND_MAX < probability) {
                openSite(p, i, j);
            }
        }
    }
}

int checkPercolation(Percolation* p) {
    for (int j = 0; j < SIZE; j++) {
        if (isFull(p, SIZE - 1, j)) {
            return 1; // Found a path from top to bottom
        }
    }
    return 0; // No path found
}

int main() {
    srand(time(NULL));
    Percolation p;
    initPercolation(&p);
    
    double openingProbability = 0.55; // Change this for different results
    simulatePercolation(&p, openingProbability);
    
    printf("Percolation grid:\n");
    printGrid(&p);
    
    if (checkPercolation(&p)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}