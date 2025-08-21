//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid size
#define N 20

// Probability of a site being open
#define P 0.5

// Union-find data structure
int uf[N*N];

// Find the root of a site
int find(int site) {
    if (uf[site] == site) {
        return site;
    } else {
        return uf[site] = find(uf[site]);
    }
}

// Union two sites
void union_sites(int site1, int site2) {
    int root1 = find(site1);
    int root2 = find(site2);
    if (root1 != root2) {
        uf[root1] = root2;
    }
}

// Check if the system percolates
int percolates() {
    // Check if the top and bottom rows are connected
    for (int i = 0; i < N; i++) {
        if (find(i) == find(N*N - 1 - i)) {
            return 1;
        }
    }
    return 0;
}

// Main function
int main() {
    // Initialize the union-find data structure
    for (int i = 0; i < N*N; i++) {
        uf[i] = i;
    }

    // Initialize the grid
    int grid[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = (rand() < P * RAND_MAX);
        }
    }

    // Iterate over the grid and connect open sites
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j]) {
                // Connect to the site above
                if (i > 0 && grid[i-1][j]) {
                    union_sites(i*N + j, (i-1)*N + j);
                }

                // Connect to the site to the left
                if (j > 0 && grid[i][j-1]) {
                    union_sites(i*N + j, i*N + j - 1);
                }

                // Connect to the site to the right
                if (j < N-1 && grid[i][j+1]) {
                    union_sites(i*N + j, i*N + j + 1);
                }

                // Connect to the site below
                if (i < N-1 && grid[i+1][j]) {
                    union_sites(i*N + j, (i+1)*N + j);
                }
            }
        }
    }

    // Print the grid
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Check if the system percolates
    if (percolates()) {
        printf("The system percolates.\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}