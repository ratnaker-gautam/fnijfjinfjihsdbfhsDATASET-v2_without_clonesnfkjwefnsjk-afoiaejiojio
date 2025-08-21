//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20

// Function to generate a random pixel color
char getRandomPixel() {
    int randColor = rand() % 10;
    switch (randColor) {
        case 0: return ' ';         // Empty space
        case 1: return '.';         // Light gray
        case 2: return '*';         // Medium gray
        case 3: return '+';         // Dark gray
        case 4: return '#';         // Cyan
        case 5: return '@';         // Bright green
        case 6: return 'o';         // Futuristic blue
        case 7: return '^';         // Neon pink
        case 8: return '~';         // Orange
        case 9: return '%';         // Yellow
        default: return ' ';        // Fallback
    }
}

// Function to create the pixel art
void createFuturisticPixelArt(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = getRandomPixel();
        }
    }
}

// Function to display the pixel art canvas
void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

// Function to clear the console (Linux)
void clearConsole() {
    printf("\033[H\033[J");
}

// Main function
int main() {
    char canvas[HEIGHT][WIDTH];
    srand(time(0)); // Seed for random number generation

    // Create and display the pixel art in a loop
    for (int cycles = 0; cycles < 10; cycles++) {
        clearConsole(); // Clear the console
        createFuturisticPixelArt(canvas); // Generate pixel art
        displayCanvas(canvas); // Display the generated art
        usleep(500000); // Pause for 0.5 seconds for visual effect
    }

    return 0;
}