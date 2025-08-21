//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// 2D grid of size N x N
int N = 5;
int grid[5][5];

// Recursively explore and mark the path from (i, j)
void explore(int i, int j) {
    if (i < 0 || i >= N || j < 0 || j >= N)
        return;
    if (grid[i][j] != 0)
        return;

    // Mark the cell as visited
    grid[i][j] = 1;

    // Explore adjacent cells
    explore(i - 1, j);
    explore(i + 1, j);
    explore(i, j - 1);
    explore(i, j + 1);
}

// Check if there is a path from top to bottom of the grid
int percolate() {
    // Initialize the grid with random values
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Explore the top row of the grid
    for (int i = 0; i < N; i++) {
        explore(i, 0);
    }

    // Check if there is a marked path to the bottom row
    for (int i = 0; i < N; i++) {
        if (grid[i][N - 1] > 0)
            return 1;
    }

    return 0;
}

int main() {
    // Run the percolation simulation multiple times
    int num_trials = 1000;
    int num_percolating = 0;

    for (int i = 0; i < num_trials; i++) {
        if (percolate())
            num_percolating++;
    }

    // Calculate the percolation probability
    double probability = (double)num_percolating / num_trials;

    // Print the percolation probability
    printf("Percolation probability: %.2f%%\n", probability * 100);

    return 0;
}