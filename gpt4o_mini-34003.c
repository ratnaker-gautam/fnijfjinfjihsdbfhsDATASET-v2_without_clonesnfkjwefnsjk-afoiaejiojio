//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    int open_sites;
} Percolation;

void initialize(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++)
        for (int j = 0; j < GRID_SIZE; j++)
            p->grid[i][j] = 0; // 0 = blocked, 1 = open
    p->open_sites = 0;
}

void print_grid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", p->grid[i][j]);
        }
        printf("\n");
    }
}

void open_site(Percolation *p, int row, int col) {
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE) {
        printf("Invalid site (%d, %d)\n", row, col);
        return;
    }
    if (p->grid[row][col] == 0) {
        p->grid[row][col] = 1; // Open site
        p->open_sites++;
    }
}

int is_open(Percolation *p, int row, int col) {
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE)
        return 0; // Out of bounds is considered closed
    return p->grid[row][col];
}

int percolates(Percolation *p) {
    for (int col = 0; col < GRID_SIZE; col++) {
        if (is_open(p, 0, col)) {
            if (dfs(p, 0, col))
                return 1;
        }
    }
    return 0;
}

int dfs(Percolation *p, int row, int col) {
    if (row == GRID_SIZE - 1) 
        return 1; // Reached bottom row

    if (!is_open(p, row, col))
        return 0;

    // Mark this site as visited
    p->grid[row][col] = 2; // Visited

    // Explore neighbors
    int found = dfs(p, row + 1, col) ||   // Down
                dfs(p, row - 1, col) ||   // Up
                dfs(p, row, col + 1) ||   // Right
                dfs(p, row, col - 1);     // Left

    // Unmark this site
    p->grid[row][col] = 1; // Set back to open
    return found;
}

int main() {
    Percolation p;
    srand(time(NULL));
    initialize(&p);

    // Open random sites
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (rand() % 2) // Randomly open sites
                open_site(&p, i, j);
        }
    }

    printf("Initial grid after opening random sites:\n");
    print_grid(&p);

    if (percolates(&p))
        printf("The system does percolate!\n");
    else
        printf("The system does not percolate.\n");

    return 0;
}