//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define GRID_SIZE 100

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create grid
    bool grid[GRID_SIZE][GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = false;
        }
    }

    // Open random sites
    int num_sites = GRID_SIZE * GRID_SIZE / 2;
    for (int i = 0; i < num_sites; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        grid[x][y] = true;
    }

    // Perform union-find on open sites
    int id[GRID_SIZE][GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            id[i][j] = i * GRID_SIZE + j;
        }
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j]) {
                // Check if any adjacent sites are open
                if (i > 0 && grid[i - 1][j]) {
                    union_find(id, i * GRID_SIZE + j, (i - 1) * GRID_SIZE + j);
                }
                if (i < GRID_SIZE - 1 && grid[i + 1][j]) {
                    union_find(id, i * GRID_SIZE + j, (i + 1) * GRID_SIZE + j);
                }
                if (j > 0 && grid[i][j - 1]) {
                    union_find(id, i * GRID_SIZE + j, i * GRID_SIZE + j - 1);
                }
                if (j < GRID_SIZE - 1 && grid[i][j + 1]) {
                    union_find(id, i * GRID_SIZE + j, i * GRID_SIZE + j + 1);
                }
            }
        }
    }

    // Check for percolation
    bool percolates = false;
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[i][0] && find(id, i * GRID_SIZE) == find(id, (GRID_SIZE - 1) * GRID_SIZE)) {
            percolates = true;
            break;
        }
    }

    // Print result
    printf("Percolation: %s\n", percolates ? "Yes" : "No");

    return 0;
}

int find(int id[], int p) {
    while (p != id[p]) {
        id[p] = id[id[p]];
        p = id[p];
    }
    return p;
}

void union_find(int id[], int p, int q) {
    int i = find(id, p);
    int j = find(id, q);
    id[i] = j;
}