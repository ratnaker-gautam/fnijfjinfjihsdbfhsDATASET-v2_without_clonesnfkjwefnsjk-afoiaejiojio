//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: Claude Shannon
/*
 * Percolation Simulator
 *
 * This program simulates the percolation process in a 2D grid of sites, where each
 * site can be either open or blocked. The program starts with a randomly generated
 * grid of sites, and then runs the percolation process until all blocked sites are
 * connected. The program then prints the final grid and the number of iterations
 * required to reach the percolation threshold.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

int main() {
    // Initialize the grid with a randomly generated pattern of open and blocked sites
    int grid[N][N];
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Run the percolation process until all blocked sites are connected
    int num_iterations = 0;
    while (1) {
        num_iterations++;

        // Check if the percolation process has reached the threshold
        int num_open_sites = 0;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (grid[i][j] == 0) {
                    num_open_sites++;
                }
            }
        }
        if (num_open_sites == N * N) {
            break;
        }

        // Perform a single iteration of the percolation process
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (grid[i][j] == 1) {
                    // Check the neighbors of the current site
                    int num_neighbors = 0;
                    if (i > 0 && grid[i - 1][j] == 0) {
                        num_neighbors++;
                    }
                    if (i < N - 1 && grid[i + 1][j] == 0) {
                        num_neighbors++;
                    }
                    if (j > 0 && grid[i][j - 1] == 0) {
                        num_neighbors++;
                    }
                    if (j < N - 1 && grid[i][j + 1] == 0) {
                        num_neighbors++;
                    }

                    // If the current site has exactly one neighbor, flip it
                    if (num_neighbors == 1) {
                        grid[i][j] = 0;
                    }
                }
            }
        }
    }

    // Print the final grid and the number of iterations required to reach the percolation threshold
    printf("Final grid:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    printf("Number of iterations: %d\n", num_iterations);

    return 0;
}