//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 16

void generatePixelArt(int art[HEIGHT][WIDTH]);
void printPixelArt(int art[HEIGHT][WIDTH]);
void setRandomColor(int art[HEIGHT][WIDTH]);
void clearScreen();

int main() {
    int pixelArt[HEIGHT][WIDTH];

    srand(time(NULL)); // Seed for random color generation
    generatePixelArt(pixelArt);
    
    while (1) {
        clearScreen();
        printPixelArt(pixelArt);
        setRandomColor(pixelArt);
        usleep(500000); // Sleep for half a second
    }

    return 0;
}

// Generate a pixel art filled with random colors
void generatePixelArt(int art[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            art[i][j] = rand() % 256; // Random intensity of color
        }
    }
}

// Print the pixel art to the console
void printPixelArt(int art[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int color = art[i][j];
            printf("\033[48;5;%dm  \033[0m", color); // Use ANSI escape codes for colors
        }
        printf("\n");
    }
}

// Set a new random color for each pixel
void setRandomColor(int art[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            art[i][j] = rand() % 256; // Assign new random intensity
        }
    }
}

// Clear the terminal screen
void clearScreen() {
    printf("\033[H\033[J"); // Move cursor to the top left and clear the screen
}