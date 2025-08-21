//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define GRID_SIZE 100
#define OPEN_PROBABILITY 0.5

// Union-find data structure
int uf_parent[GRID_SIZE * GRID_SIZE];
int uf_rank[GRID_SIZE * GRID_SIZE];

// Percolation grid
int grid[GRID_SIZE][GRID_SIZE];

// Initialize the union-find data structure
void uf_init() {
    for (int i = 0; i < GRID_SIZE * GRID_SIZE; i++) {
        uf_parent[i] = i;
        uf_rank[i] = 0;
    }
}

// Find the root of the tree containing the given element
int uf_find(int x) {
    if (uf_parent[x] != x) {
        uf_parent[x] = uf_find(uf_parent[x]);
    }
    return uf_parent[x];
}

// Merge the two trees containing the given elements
void uf_union(int x, int y) {
    int x_root = uf_find(x);
    int y_root = uf_find(y);
    if (x_root == y_root) {
        return;
    }
    if (uf_rank[x_root] < uf_rank[y_root]) {
        uf_parent[x_root] = y_root;
    } else if (uf_rank[x_root] > uf_rank[y_root]) {
        uf_parent[y_root] = x_root;
    } else {
        uf_parent[y_root] = x_root;
        uf_rank[x_root]++;
    }
}

// Initialize the grid
void grid_init() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = (random() < OPEN_PROBABILITY * RAND_MAX);
        }
    }
}

// Print the grid
void grid_print() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Check if the grid percolates
int grid_percolates() {
    // Initialize the union-find data structure
    uf_init();

    // Iterate over the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // If the site is open
            if (grid[i][j]) {
                // Union the site with its neighbors
                if (i > 0 && grid[i - 1][j]) {
                    uf_union(i * GRID_SIZE + j, (i - 1) * GRID_SIZE + j);
                }
                if (i < GRID_SIZE - 1 && grid[i + 1][j]) {
                    uf_union(i * GRID_SIZE + j, (i + 1) * GRID_SIZE + j);
                }
                if (j > 0 && grid[i][j - 1]) {
                    uf_union(i * GRID_SIZE + j, i * GRID_SIZE + j - 1);
                }
                if (j < GRID_SIZE - 1 && grid[i][j + 1]) {
                    uf_union(i * GRID_SIZE + j, i * GRID_SIZE + j + 1);
                }
            }
        }
    }

    // Check if the top and bottom rows are connected
    int top_root = uf_find(0);
    int bottom_root = uf_find((GRID_SIZE - 1) * GRID_SIZE + GRID_SIZE - 1);
    return top_root == bottom_root;
}

int main() {
    // Initialize the grid
    grid_init();

    // Print the grid
    grid_print();

    // Check if the grid percolates
    int percolates = grid_percolates();

    // Print the result
    printf("Does the grid percolate? %s\n", percolates ? "Yes" : "No");

    return 0;
}