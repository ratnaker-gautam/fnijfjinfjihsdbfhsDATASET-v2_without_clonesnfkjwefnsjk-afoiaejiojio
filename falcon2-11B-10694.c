//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char **argv) {
    // Initialize random number generator
    srand(time(NULL));

    // Define the size of the grid
    int width = 100;
    int height = 100;

    // Initialize the grid with all cells empty
    int grid[width][height];
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            grid[i][j] = 0;
        }
    }

    // Define the number of trials
    int num_trials = 1000;

    // Define the number of initial occupied cells
    int num_initial_occupied = 100;

    // Define the probability of each cell being occupied
    float probability = 0.5;

    // Initialize the number of connected components
    int num_connected_components = 0;

    // Loop through the trials
    for (int trial = 0; trial < num_trials; trial++) {
        // Loop through the cells
        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                // Generate a random number to determine if the cell is occupied
                int occupied = rand() % 2;
                if (occupied == 0) {
                    // If the cell is already occupied, remove it from the grid
                    grid[i][j] = -1;
                } else {
                    // Otherwise, set the cell to be occupied
                    grid[i][j] = 1;
                }
            }
        }

        // Calculate the number of connected components
        num_connected_components = 0;
        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                // If the cell is occupied and it is connected to at least one other occupied cell, increment the connected components counter
                if (grid[i][j] == 1 && (i > 0 && grid[i - 1][j] == 1) && (j > 0 && grid[i][j - 1] == 1) && (i < width - 1 && grid[i + 1][j] == 1) && (j < height - 1 && grid[i][j + 1] == 1)) {
                    num_connected_components++;
                }
            }
        }

        // Print the number of connected components
        printf("Trial %d: %d connected components\n", trial + 1, num_connected_components);
    }

    return 0;
}