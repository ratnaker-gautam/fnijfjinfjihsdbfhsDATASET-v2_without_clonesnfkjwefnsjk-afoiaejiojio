//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define WATER_SYMBOL 'W'
#define AIR_SYMBOL ' '
#define ROCK_SYMBOL '#'
#define ROCK_CHANCE 0.3

// The grid representing the ground
char grid[GRID_SIZE][GRID_SIZE];

// The function to generate the ground
void generate_ground() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Generate a random number between 0 and 1
            double r = (double)rand() / (double)RAND_MAX;

            // If the random number is less than the rock chance, set the grid cell to rock
            if (r < ROCK_CHANCE) {
                grid[i][j] = ROCK_SYMBOL;
            } else {
                grid[i][j] = AIR_SYMBOL;
            }
        }
    }
}

// The function to print the ground
void print_ground() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

// The main function
int main() {
    // Set the random seed
    srand(time(NULL));

    // Generate the ground
    generate_ground();

    // Print the ground
    print_ground();

    return 0;
}