//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define WIDTH 100
#define HEIGHT 100

// Probability of a cell being occupied
#define OCCUPANCY_PROBABILITY 0.5

// Union-find data structure
typedef struct {
    int *id;
    int *sz;
} UnionFind;

// Initialize the union-find data structure
void init_union_find(UnionFind *uf, int n) {
    uf->id = malloc(n * sizeof(int));
    uf->sz = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        uf->id[i] = i;
        uf->sz[i] = 1;
    }
}

// Find the root of the tree containing p
int find(UnionFind *uf, int p) {
    while (p != uf->id[p]) {
        uf->id[p] = uf->id[uf->id[p]];
        p = uf->id[p];
    }
    return p;
}

// Merge the trees containing p and q
void merge(UnionFind *uf, int p, int q) {
    int rootP = find(uf, p);
    int rootQ = find(uf, q);
    if (rootP == rootQ) return;
    if (uf->sz[rootP] < uf->sz[rootQ]) {
        uf->id[rootP] = rootQ;
        uf->sz[rootQ] += uf->sz[rootP];
    } else {
        uf->id[rootQ] = rootP;
        uf->sz[rootP] += uf->sz[rootQ];
    }
}

// Generate a random grid
void generate_grid(int grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = (rand() < RAND_MAX * OCCUPANCY_PROBABILITY) ? 1 : 0;
        }
    }
}

// Print the grid
void print_grid(int grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Check if the system percolates
int percolates(int grid[WIDTH][HEIGHT]) {
    // Initialize the union-find data structure
    UnionFind uf;
    init_union_find(&uf, WIDTH * HEIGHT);

    // Iterate over the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // If the cell is occupied
            if (grid[i][j]) {
                // Merge the cell with its neighbors
                if (i > 0 && grid[i - 1][j]) merge(&uf, i * WIDTH + j, (i - 1) * WIDTH + j);
                if (j > 0 && grid[i][j - 1]) merge(&uf, i * WIDTH + j, i * WIDTH + j - 1);
                if (i < WIDTH - 1 && grid[i + 1][j]) merge(&uf, i * WIDTH + j, (i + 1) * WIDTH + j);
                if (j < HEIGHT - 1 && grid[i][j + 1]) merge(&uf, i * WIDTH + j, i * WIDTH + j + 1);
            }
        }
    }

    // Check if the top and bottom rows are connected
    int rootTop = find(&uf, 0);
    int rootBottom = find(&uf, (WIDTH - 1) * WIDTH + HEIGHT - 1);
    return rootTop == rootBottom;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random grid
    int grid[WIDTH][HEIGHT];
    generate_grid(grid);

    // Print the grid
    printf("Grid:\n");
    print_grid(grid);

    // Check if the system percolates
    int result = percolates(grid);

    // Print the result
    printf("Percolates: %s\n", result ? "Yes" : "No");

    return 0;
}