//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 20
#define GENERATIONS 50

void initialize(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2) ? '#' : '.'; // Randomly place living or dead cells
        }
    }
}

void print_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int count_neighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip self
            int ni = x + i, nj = y + j; // Neighbor positions
            if (ni >= 0 && ni < HEIGHT && nj >= 0 && nj < WIDTH && grid[ni][nj] == '#') {
                count++;
            }
        }
    }
    return count;
}

void update_grid(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == '#' && (alive_neighbors < 2 || alive_neighbors > 3)) {
                new_grid[i][j] = '.'; // Death
            } else if (grid[i][j] == '.' && alive_neighbors == 3) {
                new_grid[i][j] = '#'; // Birth
            } else {
                new_grid[i][j] = grid[i][j]; // Stays the same
            }
        }
    }
    // Copy new grid to current grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    char grid[HEIGHT][WIDTH];
    srand(time(NULL)); // Seed the random number generator
    
    initialize(grid); // Initialize the board with random living and dead cells
    
    for (int generation = 0; generation < GENERATIONS; generation++) {
        system("clear"); // Clear the console
        printf("Generation %d:\n", generation);
        print_grid(grid); // Print the current state of the grid
        update_grid(grid); // Update the grid for the next generation
        usleep(500000); // Sleep for half a second to slow down the output
    }
  
    return 0;
}