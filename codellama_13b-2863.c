//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdio.h>
    #include <stdlib.h>
    #include <time.h>

    #define WIDTH 10
    #define HEIGHT 10
    #define SIZE (WIDTH * HEIGHT)

    // Cell state
    enum CellState {
        ALIVE,
        DEAD
    };

    // Game of Life simulation
    void simulate(int grid[SIZE][SIZE]) {
        int alive_neighbors;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                alive_neighbors = 0;
                for (int k = -1; k < 2; k++) {
                    for (int l = -1; l < 2; l++) {
                        if (i + k >= 0 && i + k < SIZE && j + l >= 0 && j + l < SIZE) {
                            alive_neighbors += grid[i + k][j + l];
                        }
                    }
                }
                if (grid[i][j] == ALIVE) {
                    if (alive_neighbors < 2 || alive_neighbors > 3) {
                        grid[i][j] = DEAD;
                    }
                } else {
                    if (alive_neighbors == 3) {
                        grid[i][j] = ALIVE;
                    }
                }
            }
        }
    }

    // Draw the grid
    void draw_grid(int grid[SIZE][SIZE]) {
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (grid[i][j] == ALIVE) {
                    printf("X");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
    }

    // Main function
    int main() {
        int grid[SIZE][SIZE];
        srand(time(NULL));

        // Initialize the grid with random values
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                grid[i][j] = rand() % 2;
            }
        }

        // Simulate the game of life
        for (int i = 0; i < 100; i++) {
            simulate(grid);
            draw_grid(grid);
            printf("\n");
        }

        return 0;
    }