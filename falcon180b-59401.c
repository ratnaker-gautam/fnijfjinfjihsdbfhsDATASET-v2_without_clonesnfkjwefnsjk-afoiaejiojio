//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 500
#define THRESHOLD 3

int main() {
    int grid[HEIGHT][WIDTH];
    int i, j;
    srand(time(NULL));

    // Initialize the grid with walls
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = 1;
        }
    }

    // Open up the top row
    for (j = 0; j < WIDTH; j++) {
        grid[0][j] = 0;
    }

    // Randomly open up additional sites
    for (int k = 0; k < DROPS; k++) {
        i = rand() % HEIGHT;
        j = rand() % WIDTH;
        if (grid[i][j] == 1) {
            grid[i][j] = 0;
        }
    }

    // Percolate the water down through the grid
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 0 && (i > 0 && grid[i-1][j] > THRESHOLD) && 
                (i < HEIGHT-1 && grid[i+1][j] > THRESHOLD) &&
                (j > 0 && grid[i][j-1] > THRESHOLD) && 
                (j < WIDTH-1 && grid[i][j+1] > THRESHOLD)) {
                grid[i][j] = 1;
            }
        }
    }

    // Print out the final grid
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }

    return 0;
}