//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define CHANCE_PER_CELL 0.5

// Function to generate a random number between 0 and 1
double rand_double(void) {
    return (double)rand() / (double)RAND_MAX;
}

// Function to simulate the percolation process
void simulate_percolation(int grid[GRID_SIZE][GRID_SIZE]) {
    int i, j;
    int percolated_cells = 0;

    // Set all cells to be unpercolated initially
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }

    // Simulate the percolation process
    for (int k = 0; k < GRID_SIZE; k++) {
        for (i = 0; i < GRID_SIZE; i++) {
            for (j = 0; j < GRID_SIZE; j++) {
                // Set the cell to be percolated if it has at least one adjacent percolated cell
                if (rand_double() <= CHANCE_PER_CELL && grid[i - 1][j] > 0 && grid[i + 1][j] > 0 && grid[i][j - 1] > 0 && grid[i][j + 1] > 0) {
                    grid[i][j] = 1;
                    percolated_cells++;
                }
            }
        }
    }

    // Print the final percolation state
    printf("Percolation state:\n");
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    printf("Percolated cells: %d\n", percolated_cells);
}

int main() {
    int grid[GRID_SIZE][GRID_SIZE];
    srand(time(NULL));

    // Simulate the percolation process
    simulate_percolation(grid);

    return 0;
}