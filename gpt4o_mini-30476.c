//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

// Function prototypes
void initialize_grid(int grid[HEIGHT][WIDTH]);
void print_grid(int grid[HEIGHT][WIDTH]);
void update_grid(int grid[HEIGHT][WIDTH]);
int count_live_neighbors(int grid[HEIGHT][WIDTH], int x, int y);

int main() {
    // Gratefully initializing the grid
    int grid[HEIGHT][WIDTH];
    initialize_grid(grid);
    
    // Setting a pattern (Glider)
    grid[1][2] = 1;
    grid[2][3] = 1;
    grid[3][1] = 1;
    grid[3][2] = 1;
    grid[3][3] = 1;

    // Prompt user for the simulation duration
    int iterations;
    printf("Welcome to the Game of Life!\n");
    printf("Please enter the number of iterations you would like to observe: ");
    scanf("%d", &iterations);

    for (int i = 0; i < iterations; i++) {
        printf("\nIteration %d:\n", i + 1);
        print_grid(grid);
        update_grid(grid);
        usleep(500000); // Sleep for 0.5 seconds
    }

    printf("Thank you for playing!\n");
    return 0;
}

// Function to initialize the grid with zeros
void initialize_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0; // All cells start as dead
        }
    }
}

// Function to print the grid
void print_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("█ "); // Live cell - represented by a block
            } else {
                printf("  "); // Dead cell - empty space
            }
        }
        printf("\n");
    }
}

// Function to update the grid based on the Game of Life rules
void update_grid(int grid[HEIGHT][WIDTH]) {
    int new_grid[HEIGHT][WIDTH] = {0}; // Temporary grid for updates

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int live_neighbors = count_live_neighbors(grid, i, j);

            // Applying the rules of the Game of Life
            if (grid[i][j] == 1) { // Alive cell
                if (live_neighbors < 2 || live_neighbors > 3) {
                    new_grid[i][j] = 0; // Cell dies
                } else {
                    new_grid[i][j] = 1; // Cell lives on
                }
            } else { // Dead cell
                if (live_neighbors == 3) {
                    new_grid[i][j] = 1; // Cell becomes alive
                }
            }
        }
    }

    // Updating the original grid with new values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

// Function to count live neighbors around a cell
int count_live_neighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue; // Skip the cell itself
            }

            int neighbor_x = x + i;
            int neighbor_y = y + j;

            // Check for valid boundaries
            if (neighbor_x >= 0 && neighbor_x < HEIGHT && neighbor_y >= 0 && neighbor_y < WIDTH) {
                count += grid[neighbor_x][neighbor_y];
            }
        }
    }
    return count;
}