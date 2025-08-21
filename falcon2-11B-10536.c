//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
    // Initialize the grid
    int grid[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = 0;
        }
    }

    // Seed the random number generator
    srand(time(0));

    // Add random fluid to the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int random = rand() % 100;
            if (random < 50) {
                grid[i][j] = 1;
            }
        }
    }

    // Simulate fluid flow
    for (int step = 0; step < 1000; step++) {
        // Check for connected regions
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (grid[i][j] == 1) {
                    int count = 0;
                    int x = i;
                    int y = j;
                    while (x < WIDTH && y < HEIGHT && grid[x][y] == 1) {
                        count++;
                        x++;
                        y++;
                    }
                    if (count >= 2) {
                        grid[x][y] = 1;
                    }
                }
            }
        }
    }

    // Print the final grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}