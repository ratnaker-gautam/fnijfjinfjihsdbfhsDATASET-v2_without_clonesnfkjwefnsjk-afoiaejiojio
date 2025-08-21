//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10 // Size of the grid

// Function prototypes
void initialize_grid(int grid[SIZE][SIZE]);
void print_grid(int grid[SIZE][SIZE]);
void simulate_percolation(int grid[SIZE][SIZE]);
int is_percolating(int grid[SIZE][SIZE]);

int main() {
    int grid[SIZE][SIZE];
    srand(time(NULL));

    printf("In this realm of love and longing, we shall simulate a dance of water through a garden of life...\n\n");

    initialize_grid(grid);
    print_grid(grid);
    simulate_percolation(grid);

    return 0;
}

// Initialize the grid with barriers and open paths
void initialize_grid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = (rand() % 10 < 3) ? 1 : 0; // 30% chance of being a barrier (1)
        }
    }
}

// Print the grid
void print_grid(int grid[SIZE][SIZE]) {
    printf("Grid of Love:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Simulate the percolation process
void simulate_percolation(int grid[SIZE][SIZE]) {
    printf("As the raindrops fall from the skies of longing, they seek paths to flow...\n");

    for (int j = 0; j < SIZE; j++) {
        // If the top row is open, start the percolation
        if (grid[0][j] == 0) {
            int x = 0, y = j;
            while (x < SIZE) {
                if (grid[x][y] == 0) {
                    grid[x][y] = 2; // Water flows
                    // Check possible directions (down, left, right)
                    if (x + 1 < SIZE && grid[x + 1][y] == 0) {
                        x++;
                    } else if (y - 1 >= 0 && grid[x][y - 1] == 0) {
                        y--;
                    } else if (y + 1 < SIZE && grid[x][y + 1] == 0) {
                        y++;
                    } else {
                        break; // Stuck in the labyrinth of life
                    }
                } else {
                    break; // Hit a barrier
                }
            }
        }
    }

    // Display the result of percolation
    printf("The water of love flowed as far as it could...\n");
    print_grid(grid);
    
    // Check if percolation occurred
    if (is_percolating(grid)) {
        printf("And alas, love has found its way to the depths of the heart!\n");
    } else {
        printf("Yet the barriers remain, and love has not reached its destination...\n");
    }
}

// Check if the water has reached the bottom
int is_percolating(int grid[SIZE][SIZE]) {
    for (int j = 0; j < SIZE; j++) {
        if (grid[SIZE-1][j] == 2) { // Water reached the last row
            return 1; // Percolates
        }
    }
    return 0; // Does not percolate
}