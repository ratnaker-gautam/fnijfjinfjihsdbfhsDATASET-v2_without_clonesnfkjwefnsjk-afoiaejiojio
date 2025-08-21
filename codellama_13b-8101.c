//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define NUM_ROWS 10
#define NUM_COLS 10

// Structure to represent a site
typedef struct {
    bool open;
    bool percolates;
} site;

// Function to initialize the sites
void init_sites(site sites[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            sites[i][j].open = false;
            sites[i][j].percolates = false;
        }
    }
}

// Function to open a site
void open_site(site sites[NUM_ROWS][NUM_COLS], int row, int col) {
    sites[row][col].open = true;
}

// Function to check if a site is open
bool is_open(site sites[NUM_ROWS][NUM_COLS], int row, int col) {
    return sites[row][col].open;
}

// Function to check if a site is percolated
bool is_percolated(site sites[NUM_ROWS][NUM_COLS], int row, int col) {
    return sites[row][col].percolates;
}

// Function to simulate a single step of the percolation process
void step(site sites[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            // If the site is open, check if it is percolated
            if (is_open(sites, i, j)) {
                // Check if the site is percolated
                bool percolated = false;
                if (i == 0) {
                    percolated = true;
                } else if (i == NUM_ROWS - 1) {
                    percolated = true;
                } else {
                    for (int k = 0; k < NUM_COLS; k++) {
                        if (is_open(sites, i + 1, k) && is_percolated(sites, i + 1, k)) {
                            percolated = true;
                            break;
                        }
                    }
                }
                // Update the percolation status of the site
                if (percolated) {
                    sites[i][j].percolates = true;
                }
            }
        }
    }
}

// Function to simulate the percolation process for a given number of steps
void simulate(site sites[NUM_ROWS][NUM_COLS], int num_steps) {
    for (int i = 0; i < num_steps; i++) {
        step(sites);
    }
}

int main() {
    // Initialize the sites
    site sites[NUM_ROWS][NUM_COLS];
    init_sites(sites);

    // Open a random site
    int row = rand() % NUM_ROWS;
    int col = rand() % NUM_COLS;
    open_site(sites, row, col);

    // Simulate the percolation process for 100 steps
    simulate(sites, 100);

    // Print the final percolation status of the sites
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (is_percolated(sites, i, j)) {
                printf("Site (%d, %d) percolates.\n", i, j);
            }
        }
    }

    return 0;
}