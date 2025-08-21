//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_DEPTH 20

int main(int argc, char *argv[]) {
    // Initialize random seed for reproducibility
    srand(time(NULL));

    // Create a 2D array to represent the grid
    int grid[WIDTH][HEIGHT];

    // Generate random numbers for each cell in the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = rand() % 2; // 0 means closed, 1 means open
        }
    }

    // Percolation simulation
    int percolated = 0;
    int open_count = 0;
    int depth = 0;

    while (depth < MAX_DEPTH) {
        // Check neighboring cells horizontally
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[0][j] && grid[WIDTH-1][j] && grid[0][j-1] && grid[WIDTH-1][j-1]) {
                open_count++;
                grid[0][j] = 0;
                grid[WIDTH-1][j] = 0;
                grid[0][j-1] = 0;
                grid[WIDTH-1][j-1] = 0;
            }
        }

        // Check neighboring cells vertically
        for (int i = 0; i < WIDTH; i++) {
            if (grid[i][0] && grid[i][HEIGHT-1] && grid[i-1][0] && grid[i-1][HEIGHT-1]) {
                open_count++;
                grid[i][0] = 0;
                grid[i][HEIGHT-1] = 0;
                grid[i-1][0] = 0;
                grid[i-1][HEIGHT-1] = 0;
            }
        }

        // Check neighboring cells diagonally
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (grid[i][j] && grid[i+1][j+1] && grid[i+1][j-1] && grid[i-1][j+1] && grid[i-1][j-1]) {
                    open_count++;
                    grid[i][j] = 0;
                    grid[i+1][j+1] = 0;
                    grid[i+1][j-1] = 0;
                    grid[i-1][j+1] = 0;
                    grid[i-1][j-1] = 0;
                }
            }
        }

        // Check if any new cells became open
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (grid[i][j]) {
                    percolated++;
                }
            }
        }

        depth++;
    }

    printf("Number of percolated cells: %d\n", percolated);
    printf("Number of open cells: %d\n", open_count);

    return 0;
}