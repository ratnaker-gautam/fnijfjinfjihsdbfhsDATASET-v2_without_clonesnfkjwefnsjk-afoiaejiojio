//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

void drawPixelArt(char pixelArt[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(pixelArt[i][j]);
        }
        putchar('\n');
    }
}

void generatePixelArt(char pixelArt[HEIGHT][WIDTH]) {
    // Random pixel characters
    char characters[] = {' ', '#', '*', '+', '@', '%', '=', '-', 'o'};
    int numChars = sizeof(characters) / sizeof(char);

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Randomly select a character
            pixelArt[i][j] = characters[rand() % numChars];
        }
    }
}

void clearScreen() {
    // Clear the terminal screen
    printf("\033[H\033[J");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Create a 2D array for pixel art
    char pixelArt[HEIGHT][WIDTH];

    // Loop to continuously generate pixel art
    while (1) {
        clearScreen();
        
        // Generate random pixel art
        generatePixelArt(pixelArt);
        
        // Draw pixel art in ASCII
        drawPixelArt(pixelArt);
        
        // Wait for user input to generate a new pattern
        printf("Press Enter to regenerate or Ctrl+C to exit...\n");
        getchar();
    }

    return 0;
}