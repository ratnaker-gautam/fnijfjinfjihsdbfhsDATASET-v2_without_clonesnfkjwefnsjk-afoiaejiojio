//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define GRID_WIDTH 100
#define GRID_HEIGHT 100

// Probability of a cell being open
#define P_OPEN 0.5

// Union-find data structure
typedef struct {
    int *id;
    int *sz;
} UnionFind;

// Create a new union-find data structure
UnionFind *UF_create(int n) {
    UnionFind *uf = malloc(sizeof(UnionFind));
    uf->id = malloc(n * sizeof(int));
    uf->sz = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        uf->id[i] = i;
        uf->sz[i] = 1;
    }
    return uf;
}

// Find the root of the tree containing p
int UF_find(UnionFind *uf, int p) {
    while (p != uf->id[p]) {
        uf->id[p] = uf->id[uf->id[p]];
        p = uf->id[p];
    }
    return p;
}

// Join the trees containing p and q
void UF_union(UnionFind *uf, int p, int q) {
    int rootP = UF_find(uf, p);
    int rootQ = UF_find(uf, q);
    if (rootP == rootQ) return;
    if (uf->sz[rootP] < uf->sz[rootQ]) {
        uf->id[rootP] = rootQ;
        uf->sz[rootQ] += uf->sz[rootP];
    } else {
        uf->id[rootQ] = rootP;
        uf->sz[rootP] += uf->sz[rootQ];
    }
}

// Open a cell at (x, y)
void open_cell(int grid[][GRID_HEIGHT], int x, int y) {
    if (grid[x][y] == 1) return;
    grid[x][y] = 1;
}

// Check if the system percolates
int percolates(int grid[][GRID_HEIGHT]) {
    // Create a union-find data structure
    UnionFind *uf = UF_create(GRID_WIDTH * GRID_HEIGHT);

    // Iterate over the grid
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            // If the cell is open, open its neighbors
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i - 1][j] == 1) UF_union(uf, i * GRID_WIDTH + j, (i - 1) * GRID_WIDTH + j);
                if (i < GRID_WIDTH - 1 && grid[i + 1][j] == 1) UF_union(uf, i * GRID_WIDTH + j, (i + 1) * GRID_WIDTH + j);
                if (j > 0 && grid[i][j - 1] == 1) UF_union(uf, i * GRID_WIDTH + j, i * GRID_WIDTH + j - 1);
                if (j < GRID_HEIGHT - 1 && grid[i][j + 1] == 1) UF_union(uf, i * GRID_WIDTH + j, i * GRID_WIDTH + j + 1);
            }
        }
    }

    // Check if the top and bottom rows are connected
    int root_top = UF_find(uf, 0);
    int root_bottom = UF_find(uf, GRID_WIDTH * GRID_HEIGHT - 1);
    if (root_top == root_bottom) return 1;

    // Otherwise, the system does not percolate
    return 0;
}

// Print the grid
void print_grid(int grid[][GRID_HEIGHT]) {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a grid
    int grid[GRID_WIDTH][GRID_HEIGHT];

    // Open cells at random
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            grid[i][j] = (rand() < P_OPEN * RAND_MAX);
        }
    }

    // Print the grid
    print_grid(grid);

    // Check if the system percolates
    int p = percolates(grid);

    // Print the result
    if (p) {
        printf("The system percolates.\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}