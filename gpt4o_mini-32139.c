//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int size;
    bool grid[MAX_SIZE][MAX_SIZE];
    int parent[MAX_SIZE * MAX_SIZE];
} Percolation;

void initPercolation(Percolation *p, int size) {
    p->size = size;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            p->grid[i][j] = false; // All sites are blocked initially
        }
    }

    for (int i = 0; i < size * size; i++) {
        p->parent[i] = i; // Each site is its own root initially
    }
}

int find(Percolation *p, int index) {
    if (p->parent[index] != index) {
        p->parent[index] = find(p, p->parent[index]); // Path compression
    }
    return p->parent[index];
}

void unionP(Percolation *p, int index1, int index2) {
    int root1 = find(p, index1);
    int root2 = find(p, index2);
    if (root1 != root2) {
        p->parent[root1] = root2; // Union the two roots
    }
}

int xyToIndex(int x, int y, int size) {
    return x * size + y; // Map 2D coordinates to 1D index
}

void openSite(Percolation *p, int x, int y) {
    if (p->grid[x][y]) return; // Site is already open
    p->grid[x][y] = true;

    int index = xyToIndex(x, y, p->size);
    if (x == 0) {
        // Connect to virtual top if the site is in the top row
        unionP(p, index, p->size * p->size);
    }
    
    // Connect to neighboring open sites
    if (x > 0 && p->grid[x - 1][y]) {
        unionP(p, index, xyToIndex(x - 1, y, p->size));
    }
    if (x < p->size - 1 && p->grid[x + 1][y]) {
        unionP(p, index, xyToIndex(x + 1, y, p->size));
    }
    if (y > 0 && p->grid[x][y - 1]) {
        unionP(p, index, xyToIndex(x, y - 1, p->size));
    }
    if (y < p->size - 1 && p->grid[x][y + 1]) {
        unionP(p, index, xyToIndex(x, y + 1, p->size));
    }

    // Check percolation
    if (x == p->size - 1 && find(p, index) == find(p, p->size * p->size)) {
        printf("Water percolates through the system at (%d, %d)!\n", x, y);
    }
}

bool percolates(Percolation *p) {
    for (int j = 0; j < p->size; j++) {
        if (find(p, xyToIndex(p->size - 1, j, p->size)) == find(p, p->size * p->size)) {
            return true;
        }
    }
    return false;
}

void displayGrid(Percolation *p) {
    printf("Current Grid State:\n");
    for (int i = 0; i < p->size; i++) {
        for (int j = 0; j < p->size; j++) {
            printf("%c ", p->grid[i][j] ? 'O' : 'X'); // O for open, X for blocked
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Percolation p;
    int gridSize = 5;
    initPercolation(&p, gridSize);

    // Randomly open sites and test percolation
    for (int i = 0; i < 10; i++) {
        int x = rand() % gridSize;
        int y = rand() % gridSize;
        printf("Trying to open site (%d, %d)...\n", x, y);
        openSite(&p, x, y);
        displayGrid(&p);
        if (percolates(&p)) {
            printf("The system has percolated!\n\n");
            break;
        }
        printf("\n");
    }

    return 0;
}