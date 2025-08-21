//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define N 10

typedef struct {
    int grid[N][N];
    int openSites;
} Percolation;

void printGrid(Percolation *p) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf("%d ", p->grid[i][j]);
        printf("\n");
    }
}

bool isValid(int x, int y, Percolation *p) {
    return x > 0 && x < N && y > 0 && y < N && p->grid[x][y] == 0;
}

void percolate(int x, int y, Percolation *p) {
    if (x > 0 && p->grid[x - 1][y] != -1 && p->grid[x - 1][y] != -2)
        p->grid[x - 1][y] = p->grid[x][y] = 1;
    if (x < N - 1 && p->grid[x + 1][y] != -1 && p->grid[x + 1][y] != -2)
        p->grid[x + 1][y] = p->grid[x][y] = 1;
    if (y > 0 && p->grid[x][y - 1] != -1 && p->grid[x][y - 1] != -2)
        p->grid[x][y - 1] = p->grid[x][y] = 1;
    if (y < N - 1 && p->grid[x][y + 1] != -1 && p->grid[x][y + 1] != -2)
        p->grid[x][y + 1] = p->grid[x][y] = 1;
}

void percolationSimulator(Percolation *p, int x, int y) {
    if (x < 0 || y < 0 || x >= N || y >= N || p->grid[x][y] != 0)
        return;

    p->grid[x][y] = -1; // mark as visited
    p->openSites--;
    percolate(x, y, p);
    percolationSimulator(p, x + 1, y);
    percolationSimulator(p, x - 1, y);
    percolationSimulator(p, x, y + 1);
    percolationSimulator(p, x, y - 1);
}

void generateRandomSite(Percolation *p) {
    int x, y;
    do {
        x = rand() % N;
        y = rand() % N;
    } while (p->grid[x][y] != 0);

    p->grid[x][y] = -2; // mark as reserved
}

void simulatePercolation(Percolation *p) {
    srand(time(NULL));
    int x, y;

    printf("Initial state:\n");
    printGrid(p);

    generateRandomSite(p);
    percolationSimulator(p, x, y);

    printf("\nFinal state:\n");
    printGrid(p);

    printf("Number of open sites: %d\n", p->openSites);
}

int main() {
    Percolation p = {.openSites = N * N};
    simulatePercolation(&p);
    return 0;
}