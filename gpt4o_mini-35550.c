//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

// Define pixel characters for illustration
#define EMPTY ' '
#define SUN 'O'
#define RAY '-'

// Function to print pixel art
void printPixelArt(char art[HEIGHT][WIDTH]) {
    for (int row = 0; row < HEIGHT; row++) {
        for (int col = 0; col < WIDTH; col++) {
            putchar(art[row][col]);
        }
        putchar('\n');
    }
}

// Function to create a sun in the pixel art
void createSun(char art[HEIGHT][WIDTH]) {
    // Initialize the pixel art with empty space
    for (int row = 0; row < HEIGHT; row++) {
        for (int col = 0; col < WIDTH; col++) {
            art[row][col] = EMPTY;
        }
    }

    // Draw the sun in the middle of the pixel art
    int sunX = WIDTH / 2;
    int sunY = HEIGHT / 2;

    // Place the sun
    art[sunY][sunX] = SUN;

    // Place rays around the sun
    for (int i = 1; i <= 2; i++) {
        // Horizontal rays
        art[sunY][sunX - i] = RAY; // left
        art[sunY][sunX + i] = RAY; // right
        
        // Vertical rays
        art[sunY - i][sunX] = RAY; // up
        art[sunY + i][sunX] = RAY; // down
    }

    // Diagonal rays
    art[sunY - 1][sunX - 1] = RAY; // top-left
    art[sunY - 1][sunX + 1] = RAY; // top-right
    art[sunY + 1][sunX - 1] = RAY; // bottom-left
    art[sunY + 1][sunX + 1] = RAY; // bottom-right
}

int main() {
    // Seed random number generator
    srand(time(NULL));

    // Create a 2D array for the pixel art
    char pixelArt[HEIGHT][WIDTH];

    // Create the sun pixel art
    createSun(pixelArt);

    // Print the pixel art
    printPixelArt(pixelArt);
    
    return 0;
}