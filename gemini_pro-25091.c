//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100              // Percolation lattice size
#define P 0.5              // Probability of site occupancy
#define MCSTEPS 1000000    // Monte Carlo steps

// Lattice of site occupancy states
int lattice[N][N];

// Initialize the lattice with random site occupancy states
void init_lattice() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            lattice[i][j] = (rand() / (RAND_MAX + 1.0)) < P;
        }
    }
}

// Perform a Monte Carlo simulation to determine percolation
int simulate_percolation() {
    int i, j, k;
    int x, y;
    int percolates = 0;

    // Initialize the lattice
    init_lattice();

    // Perform MC steps
    for (k = 0; k < MCSTEPS; k++) {
        // Choose a random site
        x = rand() % N;
        y = rand() % N;

        // Flip the site state
        lattice[x][y] = !lattice[x][y];

        // Check for percolation
        if (x == 0 || y == 0 || x == N - 1 || y == N - 1) {
            if (lattice[x][y]) {
                percolates = 1;
                break;
            }
        } else {
            if (lattice[x - 1][y] || lattice[x + 1][y] ||
                lattice[x][y - 1] || lattice[x][y + 1]) {
                percolates = 1;
                break;
            }
        }
    }

    return percolates;
}

int main() {
    int i, j;
    int num_percolates = 0;

    // Initialize the random number generator
    srand(time(NULL));

    // Perform multiple simulations to estimate percolation probability
    for (i = 0; i < 1000; i++) {
        num_percolates += simulate_percolation();
    }

    // Print the estimated percolation probability
    printf("Estimated percolation probability: %f\n",
           (double)num_percolates / 1000.0);

    return 0;
}