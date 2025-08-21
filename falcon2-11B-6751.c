//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Declare a 2D array to represent the game grid
    int grid[100][100];

    // Seed the grid with initial configuration
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            grid[i][j] = (i == j || i + j == 100)? 1 : 0;
        }
    }

    // Print the initial grid
    printf("Initial grid:\n");
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf("%3d ", grid[i][j]);
        }
        printf("\n");
    }

    // Perform the Game of Life simulation for 10 iterations
    for (int i = 0; i < 10; i++) {
        // Calculate the next state of each cell based on its current state and its neighbors
        for (int i = 0; i < 100; i++) {
            for (int j = 0; j < 100; j++) {
                int numNeighbors = 0;
                for (int x = -1; x <= 1; x++) {
                    for (int y = -1; y <= 1; y++) {
                        if (x == 0 && y == 0) continue;
                        if (i + x >= 0 && i + x < 100 && j + y >= 0 && j + y < 100) {
                            numNeighbors++;
                        }
                    }
                }
                int nextState = 0;
                if (grid[i][j] == 1 && (numNeighbors == 2 || numNeighbors == 3)) {
                    nextState = 1;
                } else if (grid[i][j] == 0 && numNeighbors == 3) {
                    nextState = 1;
                }
                grid[i][j] = nextState;
            }
        }

        // Print the next grid state
        printf("Iteration %d:\n", i + 1);
        for (int i = 0; i < 100; i++) {
            for (int j = 0; j < 100; j++) {
                printf("%3d ", grid[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}