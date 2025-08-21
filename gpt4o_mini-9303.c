//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 20 // Maximum size of the grid

// Function to generate a pixel art grid
void generate_pixel_art(char grid[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    // Example pixel art pattern represented by characters
    const char pattern[MAX_SIZE][MAX_SIZE] = {
        {' ', ' ', 'O', 'O', ' ', ' ', ' '},
        {' ', 'O', ' ', ' ', 'O', ' ', ' '},
        {'O', ' ', ' ', ' ', ' ', 'O', ' '},
        {' ', 'O', ' ', ' ', 'O', ' ', ' '},
        {' ', ' ', 'O', 'O', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' '},
    };

    // Copy the defined pattern into the grid
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            grid[i][j] = pattern[i][j];
        }
    }
}

// Function to display the pixel art grid
void display_grid(char grid[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    char grid[MAX_SIZE][MAX_SIZE];
    int rows = 6;
    int cols = 7;

    // Seed for random number generation
    srand(time(NULL));

    // Generate pixel art
    generate_pixel_art(grid, rows, cols);

    // Display the created pixel art
    printf("Pixel Art Generated:\n");
    display_grid(grid, rows, cols);

    return 0;
}