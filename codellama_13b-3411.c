//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: safe
/*
 * Percolation Simulator
 *
 * This program simulates the percolation of a system of porous media.
 * It uses a 2D array to represent the system, where each element represents
 * a site in the system. If the element is 0, it is considered to be a barrier,
 * and if it is 1, it is considered to be a site that can percolate.
 *
 * The program starts by initializing the 2D array with a random pattern
 * of barriers and sites. It then iterates over each site in the array
 * and checks if it is connected to any other site that is already percolated.
 * If it is, it updates the site to be percolated. The program continues
 * to iterate over the array until all sites are percolated.
 *
 * The program then prints the final 2D array to the console.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// Function to check if a site is percolated
int is_percolated(int x, int y, int grid[WIDTH][HEIGHT]) {
    // Check if the site is in the bounds of the grid
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return 0;
    }

    // Check if the site is percolated
    if (grid[x][y] == 1) {
        return 1;
    }

    return 0;
}

// Function to update the site to be percolated
void update_site(int x, int y, int grid[WIDTH][HEIGHT]) {
    // Update the site to be percolated
    grid[x][y] = 1;
}

int main() {
    // Initialize the 2D array
    int grid[WIDTH][HEIGHT];

    // Set the random seed
    srand(time(NULL));

    // Initialize the grid with a random pattern of barriers and sites
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            if (rand() % 2 == 0) {
                grid[x][y] = 1;
            } else {
                grid[x][y] = 0;
            }
        }
    }

    // Iterate over each site in the array
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            // Check if the site is percolated
            if (is_percolated(x, y, grid) == 1) {
                // Update the site to be percolated
                update_site(x, y, grid);

                // Check if the site is connected to any other site that is already percolated
                if (is_percolated(x - 1, y, grid) == 1 ||
                    is_percolated(x + 1, y, grid) == 1 ||
                    is_percolated(x, y - 1, grid) == 1 ||
                    is_percolated(x, y + 1, grid) == 1) {
                    // Update the site to be percolated
                    update_site(x, y, grid);
                }
            }
        }
    }

    // Print the final 2D array to the console
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            if (grid[x][y] == 1) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }

    return 0;
}