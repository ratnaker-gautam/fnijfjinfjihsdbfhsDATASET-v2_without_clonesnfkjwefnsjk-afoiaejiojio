//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>
#define WIDTH 100
#define HEIGHT 100
#define DROPLET_RADIUS 10
int main()
{
    // Initialize the grid with water droplets
    int grid[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = -1; // No droplet at this location
        }
    }
    // Add water droplets to the grid randomly
    srand(time(NULL));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (rand() % 100 < 50) {
                grid[i][j] = 1; // Water droplet at this location
            }
        }
    }
    // Simulate the percolation of water droplets
    bool percolated = false;
    int max_x = 0;
    int max_y = 0;
    int max_radius = 0;
    int count = 0;
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j] == 1) {
                count++;
                // Check if the droplet has percolated
                int x = i;
                int y = j;
                int radius = 0;
                while (true) {
                    if (grid[x][y] == 1 && abs(x - i) <= DROPLET_RADIUS && abs(y - j) <= DROPLET_RADIUS) {
                        radius++;
                        x += 1;
                        y += 1;
                    } else {
                        break;
                    }
                }
                if (radius > max_radius) {
                    max_x = i;
                    max_y = j;
                    max_radius = radius;
                }
            }
        }
    }
    printf("Number of water droplets: %d\n", count);
    printf("Maximum radius of percolation: %d\n", max_radius);
    printf("Location of percolation: (%d, %d)\n", max_x, max_y);
    return 0;
}