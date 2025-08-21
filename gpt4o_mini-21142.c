//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define GRID_SIZE 10

// Function prototypes
void print_grid(int grid[GRID_SIZE][GRID_SIZE]);
void percolate(int grid[GRID_SIZE][GRID_SIZE]);
bool is_full(int grid[GRID_SIZE][GRID_SIZE]);
void rain_dance();

int main() {
    srand(time(NULL)); // Seed the random number generator
    int grid[GRID_SIZE][GRID_SIZE] = {0};

    printf("Welcome to the Great Percolation Simulator!\n");
    printf("Where water likes to spread more than your gossip!\n\n");

    // Let's start the wild water party!
    rain_dance();

    // Fill the grid with pipes (1s) and spaces (0s)
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2; // 0 or 1 randomly
        }
    }

    printf("Here is your grid of pipes and holes (1s and 0s):\n");
    print_grid(grid);
    percolate(grid);

    if (is_full(grid)) {
        printf("Congratulations! Water percolated through. " 
               "You might want to call a plumber though!\n");
    } else {
        printf("Oops! The water got stuck. Better luck next time!\n");
    }

    return 0;
}

// Print the grid
void print_grid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Simulate percolation!
void percolate(int grid[GRID_SIZE][GRID_SIZE]) {
    printf("\nWater is coming! Let's see how it flows...\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == 1) {
                // Water flows downwards if there's a pipe below
                if (i + 1 < GRID_SIZE && grid[i + 1][j] == 1) {
                    printf("Water at (%d, %d) flowing down to (%d, %d)!\n", i, j, i + 1, j);
                    grid[i + 1][j] = 2; // Mark as 'watered'
                }
            }
        }
    }
    print_grid(grid);
}

// Check if percolation is successful
bool is_full(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (grid[GRID_SIZE - 1][j] == 2) { // Check last row for water presence
            return true; // Water reached the bottom
        }
    }
    return false; // Never made it to the bottom
}

// Let's dance for rain!
void rain_dance() {
    printf("Let's do a little rain dance! 💃🌧️\n");
    for (int i = 0; i < 5; i++) {
        printf("Spin around! Jump! Clap your hands!\n");
        sleep(1); // Pause for dramatic effect
    }
    printf("And voilà! Rain is here!\n");
}