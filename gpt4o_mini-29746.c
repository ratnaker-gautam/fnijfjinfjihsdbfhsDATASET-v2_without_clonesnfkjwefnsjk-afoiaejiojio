//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20  // Size of the grid
#define EMPTY 0       // Empty site
#define FULL 1        // Full site
#define BLOCKED 2     // Blocked site

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    int open_sites;
} Percolation;

void initialize(Percolation *percolation) {
    percolation->open_sites = 0;
    for(int i = 0; i < GRID_SIZE; i++) {
        for(int j = 0; j < GRID_SIZE; j++) {
            percolation->grid[i][j] = EMPTY;
        }
    }
}

void print_grid(Percolation *percolation) {
    for(int i = 0; i < GRID_SIZE; i++) {
        for(int j = 0; j < GRID_SIZE; j++) {
            if(percolation->grid[i][j] == EMPTY) {
                printf(". ");
            } else if(percolation->grid[i][j] == FULL) {
                printf("F ");
            } else {
                printf("X ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int is_valid(int row, int col) {
    return row >= 0 && row < GRID_SIZE && col >= 0 && col < GRID_SIZE;
}

void open_site(Percolation *percolation, int row, int col) {
    if (is_valid(row, col) && percolation->grid[row][col] == EMPTY) {
        percolation->grid[row][col] = FULL;
        percolation->open_sites++;
    }
}

void block_site(Percolation *percolation, int row, int col) {
    if (is_valid(row, col) && percolation->grid[row][col] == EMPTY) {
        percolation->grid[row][col] = BLOCKED;
    }
}

int is_percolating(Percolation *percolation) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (percolation->grid[0][j] == FULL) {
            return 1; // Found full site in the first row
        }
    }
    return 0;
}

void simulate(Percolation *percolation, int iterations) {
    srand(time(NULL));

    for (int i = 0; i < iterations; i++) {
        int row = rand() % GRID_SIZE;
        int col = rand() % GRID_SIZE;

        // Randomly decide to open or block the site
        if ((rand() % 2) == 0) {
            open_site(percolation, row, col);
        } else {
            block_site(percolation, row, col);
        }

        print_grid(percolation);

        if (is_percolating(percolation)) {
            printf("The system percolated after %d iterations.\n", i + 1);
            return;
        }
    }
    printf("The system did not percolate after %d iterations.\n", iterations);
}

int main() {
    Percolation percolation;
    initialize(&percolation);

    int iterations = 100; // Number of iterations for the simulation
    simulate(&percolation, iterations);

    return 0;
}