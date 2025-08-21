//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10        // Size of the grid
#define OPEN 1         // State for open site
#define BLOCKED 0      // State for blocked site

typedef struct {
    int grid[SIZE][SIZE];  // Grid to represent the system
} Percolation;

void initialize_grid(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = BLOCKED; // Initialize all sites as blocked
        }
    }
}

void print_grid(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (p->grid[i][j] == OPEN)
                printf(" O ");
            else
                printf(" X ");
        }
        printf("\n");
    }
    printf("\n");
}

void open_site(Percolation *p, float probability) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((float)rand() / RAND_MAX < probability) {
                p->grid[i][j] = OPEN; // Site becomes open based on probability
            }
        }
    }
}

bool is_open(Percolation *p, int i, int j) {
    return (i >= 0 && i < SIZE && j >= 0 && j < SIZE && p->grid[i][j] == OPEN);
}

bool check_percolation_util(Percolation *p, int i, int j, bool visited[SIZE][SIZE]) {
    if (i == SIZE - 1) return true; // Reached the bottom row
    if (!is_open(p, i, j) || visited[i][j]) return false;

    visited[i][j] = true; // Mark as visited

    // Explore all four directions
    if (check_percolation_util(p, i + 1, j, visited)) return true; // down
    if (check_percolation_util(p, i, j + 1, visited)) return true; // right
    if (check_percolation_util(p, i - 1, j, visited)) return true; // up
    if (check_percolation_util(p, i, j - 1, visited)) return true; // left

    return false; // No path found
}

bool check_percolation(Percolation *p) {
    bool visited[SIZE][SIZE] = { false }; // Tracks visited sites
    for (int j = 0; j < SIZE; j++) {
        if (is_open(p, 0, j)) { // Check from top row
            if (check_percolation_util(p, 0, j, visited)) {
                return true;
            }
        }
    }
    return false;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Percolation p;
    initialize_grid(&p);

    float probability = 0.5; // Probability for a site to be open
    open_site(&p, probability);

    printf("Grid state (O = open, X = blocked):\n");
    print_grid(&p);

    if (check_percolation(&p)) {
        printf("Percolation occurs!\n");
    } else {
        printf("No percolation!\n");
    }

    return 0;
}