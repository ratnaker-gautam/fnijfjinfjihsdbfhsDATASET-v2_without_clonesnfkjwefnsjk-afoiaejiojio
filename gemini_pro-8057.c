//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define WIDTH 80
#define HEIGHT 50

// Number of generations to simulate
#define GENERATIONS 500

// Cell states
#define ALIVE 'X'
#define DEAD ' '

// Initialize the grid with a random pattern
void initialize_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2 == 0) ? ALIVE : DEAD;
        }
    }
}

// Print the grid to the console
void print_grid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

// Count the number of living neighbors for a given cell
int count_neighbors(char grid[HEIGHT][WIDTH], int i, int j) {
    int count = 0;
    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            if (x == 0 && y == 0) {
                continue;
            }
            int neighbor_i = i + x;
            int neighbor_j = j + y;
            if (neighbor_i >= 0 && neighbor_i < HEIGHT && neighbor_j >= 0 && neighbor_j < WIDTH) {
                if (grid[neighbor_i][neighbor_j] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}

// Update the grid based on the rules of the Game of Life
void update_grid(char grid[HEIGHT][WIDTH]) {
    char new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    new_grid[i][j] = DEAD;
                } else {
                    new_grid[i][j] = ALIVE;
                }
            } else if (grid[i][j] == DEAD) {
                if (neighbors == 3) {
                    new_grid[i][j] = ALIVE;
                } else {
                    new_grid[i][j] = DEAD;
                }
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the grid
    char grid[HEIGHT][WIDTH];

    // Initialize the grid with a random pattern
    initialize_grid(grid);

    // Print the initial grid
    print_grid(grid);

    // Simulate the Game of Life for a number of generations
    for (int i = 0; i < GENERATIONS; i++) {
        // Update the grid based on the rules of the game
        update_grid(grid);

        // Print the updated grid
        printf("\nGeneration %d\n", i + 1);
        print_grid(grid);

        // Wait for a key press to continue
        printf("Press any key to continue...");
        getchar();
    }

    return 0;
}