//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 1000
#define HEIGHT 1000

// Function to simulate percolation
void percolate(int grid[HEIGHT][WIDTH]) {
    int x, y, i, j;
    
    // Initialize grid with random values
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    
    // Perform percolation simulation
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                x = j - 1;
                y = i - 1;
                
                // Check if cell is valid and not visited
                while (x >= 0 && y >= 0 && x < WIDTH && y < HEIGHT && grid[y][x] == 1) {
                    grid[y][x] = 0;
                    x--;
                    y--;
                }
            }
        }
    }
    
    // Print the final grid
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int grid[HEIGHT][WIDTH];
    
    // Initialize grid with random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    
    // Perform percolation simulation
    percolate(grid);
    
    return 0;
}