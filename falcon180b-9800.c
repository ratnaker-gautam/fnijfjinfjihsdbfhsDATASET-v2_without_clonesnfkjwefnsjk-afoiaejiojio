//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define NUM_DROPS 1000
#define DROP_PROBABILITY 0.5

int main() {
    int grid[HEIGHT][WIDTH];
    int i, j;

    // Initialize the grid with walls
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = 1;
        }
    }

    // Open the top row
    for (j = 0; j < WIDTH; j++) {
        grid[0][j] = 0;
    }

    // Simulate drops
    srand(time(NULL));
    int num_drops = 0;
    while (num_drops < NUM_DROPS) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (grid[y][x] == 1) {
            grid[y][x] = 0;
            num_drops++;
        }
    }

    // Print the grid
    printf("Percolation simulation:\n");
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