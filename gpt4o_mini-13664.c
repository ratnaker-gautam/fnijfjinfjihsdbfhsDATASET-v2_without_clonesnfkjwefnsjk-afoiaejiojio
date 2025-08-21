//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20

typedef struct {
    int grid[SIZE][SIZE];
    int openSites;
} Percolation;

void initialize(Percolation *p);
void openSite(Percolation *p, int row, int col);
int isOpen(Percolation *p, int row, int col);
int isFull(Percolation *p, int row, int col);
void printGrid(Percolation *p);
void simulate(Percolation *p);

int main() {
    srand(time(NULL)); // Seed random number generator

    Percolation p;
    initialize(&p);

    printf("Initial grid:\n");
    printGrid(&p);

    simulate(&p);

    return 0;
}

void initialize(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = 0; // 0 = blocked, 1 = open
        }
    }
    p->openSites = 0;
}

void openSite(Percolation *p, int row, int col) {
    if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && p->grid[row][col] == 0) {
        p->grid[row][col] = 1; // Mark as open
        p->openSites++;
    }
}

int isOpen(Percolation *p, int row, int col) {
    return (row >= 0 && row < SIZE && col >= 0 && col < SIZE) ? p->grid[row][col] : 0;
}

int isFull(Percolation *p, int row, int col) {
    // Simplified; only checking for the top row of grid
    if (row == 0 && isOpen(p, row, col)) {
        return 1;
    }

    if (isOpen(p, row, col)) {
        if (isFull(p, row - 1, col) ||
            isFull(p, row, col - 1) ||
            isFull(p, row, col + 1)) {
            return 1;
        }
    }
    return 0;
}

void printGrid(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", p->grid[i][j]);
        }
        printf("\n");
    }
}

void simulate(Percolation *p) {
    for (int t = 0; t < SIZE * SIZE; t++) {
        int row = rand() % SIZE;
        int col = rand() % SIZE;

        openSite(p, row, col);
        printf("Opened site %d, %d\n", row, col);
        printGrid(p);

        // Check if any site in the last row is full
        for (int j = 0; j < SIZE; j++) {
            if (isFull(p, SIZE - 1, j)) {
                printf("Percolation occurs!\n");
                return;
            }
        }
    }

    printf("No percolation after maximum attempts.\n");
}