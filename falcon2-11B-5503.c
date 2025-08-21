//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int grid[50][50];
    int occupied[50][50];
    int num_occupied = 0;
    int num_neighbors = 0;
    int i, j;

    // Initialize the grid with random values
    for (i = 0; i < 50; i++) {
        for (j = 0; j < 50; j++) {
            grid[i][j] = rand() % 2;
            occupied[i][j] = 0;
        }
    }

    // Percolation simulation
    srand(time(NULL));

    for (int t = 0; t < 100; t++) {
        for (i = 0; i < 50; i++) {
            for (j = 0; j < 50; j++) {
                // Check if the cell is occupied
                if (grid[i][j] == 1) {
                    // Check if the cell has 2 or more occupied neighbors
                    if (num_neighbors >= 2) {
                        // Occupied cell stays occupied
                        occupied[i][j] = 1;
                    } else {
                        // Unoccupied cell becomes occupied
                        occupied[i][j] = 1;
                    }
                }
            }
        }

        // Count the number of occupied cells
        for (i = 0; i < 50; i++) {
            for (j = 0; j < 50; j++) {
                if (occupied[i][j] == 1) {
                    num_occupied++;
                }
            }
        }

        // Print the grid and the number of occupied cells
        printf("Iteration %d:\n", t);
        for (i = 0; i < 50; i++) {
            for (j = 0; j < 50; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
        printf("Number of occupied cells: %d\n", num_occupied);
    }

    return 0;
}