//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 5000
#define THRESHOLD 3

int main() {
    int grid[HEIGHT][WIDTH];
    int count = 0;
    int i, j;

    // Initialize the grid with walls
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = 1;
        }
    }

    // Randomly remove some walls to create holes
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (rand() % 2 == 1) {
                grid[i][j] = 0;
            }
        }
    }

    // Simulate water drops
    for (i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        // Check if the drop falls through the hole
        if (grid[y][x] == 0) {
            count++;

            // Check if the drop reaches the bottom
            if (y == HEIGHT - 1) {
                printf("Drop %d reached the bottom!\n", i + 1);
            }
        }
    }

    // Print the grid
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}