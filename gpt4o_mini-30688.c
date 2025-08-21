//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the pixel art
#define WIDTH 16
#define HEIGHT 16

// Function to generate pixel art
void generatePixelArt(char art[HEIGHT][WIDTH]) {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random pixel art
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int randColor = rand() % 7; // Random number from 0 to 6
            switch (randColor) {
                case 0: art[y][x] = ' '; break; // Empty pixel
                case 1: art[y][x] = '.'; break; // Light pixel
                case 2: art[y][x] = '*'; break; // Medium pixel
                case 3: art[y][x] = '#'; break; // Dark pixel
                case 4: art[y][x] = '+'; break; // Detail pixel
                case 5: art[y][x] = 'O'; break; // Circle pixel
                case 6: art[y][x] = '@'; break; // Full block pixel
            }
        }
    }
}

// Function to display the pixel art in the console
void displayPixelArt(char art[HEIGHT][WIDTH]) {
    printf("\nGenerated Pixel Art:\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", art[y][x]);
        }
        printf("\n");
    }
}

int main() {
    // Create an array to hold the pixel art
    char pixelArt[HEIGHT][WIDTH];

    // Generate the pixel art
    generatePixelArt(pixelArt);

    // Display the pixel art
    displayPixelArt(pixelArt);

    return 0;
}