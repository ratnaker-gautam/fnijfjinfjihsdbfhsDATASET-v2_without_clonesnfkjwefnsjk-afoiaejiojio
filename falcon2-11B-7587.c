//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 20
#define NUM_CELLS 100
#define NUM_GENERATIONS 10

// Global variables
int grid[NUM_CELLS][NUM_CELLS];
int generations = 0;

// Print the grid
void printGrid() {
    for (int i = 0; i < NUM_CELLS; i++) {
        for (int j = 0; j < NUM_CELLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Initialize the grid with random live cells
void initGrid() {
    for (int i = 0; i < NUM_CELLS; i++) {
        for (int j = 0; j < NUM_CELLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Run the Game of Life
void runGame() {
    srand(time(NULL));
    initGrid();

    for (int i = 0; i < NUM_GENERATIONS; i++) {
        generations++;

        // Check for live cells with 3 or 4 neighbors
        for (int i = 0; i < NUM_CELLS; i++) {
            for (int j = 0; j < NUM_CELLS; j++) {
                int liveNeighbors = 0;

                // Top neighbors
                if (i > 0) {
                    if (grid[i-1][j] == 1) {
                        liveNeighbors++;
                    }
                }

                // Bottom neighbors
                if (i < NUM_CELLS - 1) {
                    if (grid[i+1][j] == 1) {
                        liveNeighbors++;
                    }
                }

                // Left neighbors
                if (j > 0) {
                    if (grid[i][j-1] == 1) {
                        liveNeighbors++;
                    }
                }

                // Right neighbors
                if (j < NUM_CELLS - 1) {
                    if (grid[i][j+1] == 1) {
                        liveNeighbors++;
                    }
                }

                // Update cell's state
                if (grid[i][j] == 1 && (liveNeighbors == 2 || liveNeighbors == 3)) {
                    grid[i][j] = 1;
                } else if (grid[i][j] == 0 && liveNeighbors == 3) {
                    grid[i][j] = 1;
                }
            }
        }
    }

    printf("Generations: %d\n", generations);
}

int main() {
    runGame();

    return 0;
}