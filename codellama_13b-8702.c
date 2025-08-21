//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: visionary
/*
 * Percolation Simulator Example Program
 *
 * This program simulates the percolation of water through a network of pipes.
 * It uses a Monte Carlo method to calculate the probability of water
 * percolating through the network.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of pipes in the network
#define N_PIPES 1000

// Define the probability of a pipe being open
#define OPEN_PROB 0.5

// Define the number of simulation runs
#define N_RUNS 10000

int main() {
    // Initialize the pipes as closed
    int pipes[N_PIPES];
    for (int i = 0; i < N_PIPES; i++) {
        pipes[i] = 0;
    }

    // Randomly open pipes with probability OPEN_PROB
    srand(time(NULL));
    for (int i = 0; i < N_PIPES; i++) {
        if (rand() < OPEN_PROB) {
            pipes[i] = 1;
        }
    }

    // Simulate percolation
    int percolated = 0;
    for (int i = 0; i < N_RUNS; i++) {
        // Choose a random pipe to fill with water
        int pipe = rand() % N_PIPES;

        // Check if the pipe is open
        if (pipes[pipe] == 1) {
            // Fill the pipe with water
            pipes[pipe] = 2;

            // Check if the water has percolated through the network
            if (has_percolated(pipes)) {
                percolated++;
            }
        }
    }

    // Print the probability of percolation
    double probability = (double) percolated / N_RUNS;
    printf("Probability of percolation: %f\n", probability);

    return 0;
}

// Check if the water has percolated through the network
int has_percolated(int pipes[]) {
    // Check if the first pipe is filled with water
    if (pipes[0] == 2) {
        return 1;
    }

    // Check if any pipe is connected to a filled pipe
    for (int i = 1; i < N_PIPES; i++) {
        if (pipes[i] == 2) {
            // Check if the pipe is connected to the first pipe
            if (pipes[i - 1] == 2) {
                return 1;
            }
        }
    }

    return 0;
}