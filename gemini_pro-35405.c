//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define GRID_SIZE 100 // Size of the grid
#define P_THRESH 0.5 // Threshold for percolation
#define NUM_SIMS 10000 // Number of simulations

// Function to generate a random number between [0, 1)
double rand_double() {
    return (double)rand() / (double)RAND_MAX;
}

// Function to check if a site is open
int is_open(double p) {
    return rand_double() <= p;
}

// Function to perform a bond percolation simulation
int percolation_simulation(double p) {
    // Initialize the grid
    int grid[GRID_SIZE][GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = is_open(p);
        }
    }

    // Check for percolation
    int percolates = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        // Check if the top row is open
        if (grid[i][0] == 1) {
            // Perform a depth-first search to check if the bottom row is reachable
            int stack[GRID_SIZE * GRID_SIZE];
            int stack_top = 0;
            stack[stack_top++] = i * GRID_SIZE;
            while (stack_top > 0) {
                int current_site = stack[--stack_top];
                int x = current_site / GRID_SIZE;
                int y = current_site % GRID_SIZE;
                // Mark the site as visited
                grid[x][y] = -1;
                // Check if the site is on the bottom row
                if (x == GRID_SIZE - 1) {
                    percolates = 1;
                    break;
                }
                // Check if the site has any open neighbors
                if (grid[x + 1][y] == 1 && grid[x + 1][y] != -1) {
                    stack[stack_top++] = (x + 1) * GRID_SIZE + y;
                }
                if (grid[x - 1][y] == 1 && grid[x - 1][y] != -1) {
                    stack[stack_top++] = (x - 1) * GRID_SIZE + y;
                }
                if (grid[x][y + 1] == 1 && grid[x][y + 1] != -1) {
                    stack[stack_top++] = x * GRID_SIZE + y + 1;
                }
                if (grid[x][y - 1] == 1 && grid[x][y - 1] != -1) {
                    stack[stack_top++] = x * GRID_SIZE + y - 1;
                }
            }
        }
    }

    return percolates;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Run the simulation for different values of p
    for (double p = 0.1; p <= 1.0; p += 0.1) {
        // Calculate the fraction of simulations that percolate
        int num_percolates = 0;
        for (int i = 0; i < NUM_SIMS; i++) {
            num_percolates += percolation_simulation(p);
        }
        double frac_percolates = (double)num_percolates / (double)NUM_SIMS;

        // Calculate the statistical error
        double error = sqrt(frac_percolates * (1 - frac_percolates) / NUM_SIMS);

        // Print the results
        printf("p = %.2f, frac_percolates = %.4f +/- %.4f\n", p, frac_percolates, error);
    }

    return 0;
}