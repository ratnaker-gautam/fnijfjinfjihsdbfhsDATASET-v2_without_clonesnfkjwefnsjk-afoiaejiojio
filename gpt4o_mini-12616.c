//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10 // Size of percolation grid
#define OPEN 1
#define BLOCKED 0

typedef struct {
    int grid[N][N];
    int cluster[N*N];
    int size[N*N];
    int count;
} Percolation;

void initialize(Percolation *p) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            p->grid[i][j] = BLOCKED;
    
    for (int i = 0; i < N*N; i++) {
        p->cluster[i] = i; // each site points to itself
        p->size[i] = 1; // initial size of 1
    }
    p->count = 0; // initially no opened sites
}

int find(Percolation *p, int x) {
    if (p->cluster[x] != x)
        p->cluster[x] = find(p, p->cluster[x]);
    return p->cluster[x];
}

void unionSets(Percolation *p, int x, int y) {
    int rootX = find(p, x);
    int rootY = find(p, y);
    
    if (rootX != rootY) {
        if (p->size[rootX] < p->size[rootY]) {
            p->cluster[rootX] = rootY;
            p->size[rootY] += p->size[rootX];
        } else {
            p->cluster[rootY] = rootX;
            p->size[rootX] += p->size[rootY];
        }
    }
}

void openSite(Percolation *p, int row, int col) {
    if (row < 0 || col < 0 || row >= N || col >= N)
        return; // Out of bounds
    if (p->grid[row][col] == OPEN)
        return; // Already opened

    p->grid[row][col] = OPEN;
    p->count++; // Counter for opened sites

    int index = row * N + col;

    // Connect to adjacent open sites
    if (row > 0 && p->grid[row - 1][col] == OPEN)
        unionSets(p, index, (row - 1) * N + col);
    if (row < N - 1 && p->grid[row + 1][col] == OPEN)
        unionSets(p, index, (row + 1) * N + col);
    if (col > 0 && p->grid[row][col - 1] == OPEN)
        unionSets(p, index, row * N + (col - 1));
    if (col < N - 1 && p->grid[row][col + 1] == OPEN)
        unionSets(p, index, row * N + (col + 1));
}

int percolates(Percolation *p) {
    for (int col = 0; col < N; col++) {
        if (find(p, col) == find(p, N*(N-1) + col)) // Check if top row connects to bottom row
            return 1; // Percolates
    }
    return 0; // Does not percolate
}

void printGrid(Percolation *p) {
    printf("Percolation Grid:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", p->grid[i][j]);
        }
        printf("\n");
    }
}

void randomOpenSites(Percolation *p, int num) {
    srand(time(0));
    for (int i = 0; i < num; i++) {
        int row = rand() % N;
        int col = rand() % N;
        openSite(p, row, col);
        printGrid(p);
        if (percolates(p)) {
            printf("The system percolates!\n");
            return;
        }
    }
    printf("The system does not percolate.\n");
}

int main() {
    Percolation p;
    initialize(&p);
    
    int totalSites = N * N;
    int numOpenSites = rand() % totalSites / 2; // Open up to half the sites randomly

    randomOpenSites(&p, numOpenSites);

    printGrid(&p);
    return 0;
}