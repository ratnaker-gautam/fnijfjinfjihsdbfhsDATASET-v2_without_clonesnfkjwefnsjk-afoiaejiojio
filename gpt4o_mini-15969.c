//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

// Define some colors for the pixel art
#define COLOR_BLACK "\033[30m"
#define COLOR_RED "\033[31m"
#define COLOR_GREEN "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_BLUE "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN "\033[36m"
#define COLOR_WHITE "\033[37m"
#define COLOR_RESET "\033[0m"

// Function to initialize the pixel array
void initializePixelArray(char pixelArray[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixelArray[y][x] = ' '; // Initialize with empty space
        }
    }
}

// Function to draw a simple heart shape
void drawHeart(char pixelArray[HEIGHT][WIDTH]) {
    pixelArray[3][5] = '*';
    pixelArray[3][6] = '*';
    pixelArray[2][4] = '*';
    pixelArray[2][5] = '*';
    pixelArray[2][6] = '*';
    pixelArray[2][7] = '*';
    pixelArray[1][3] = '*';
    pixelArray[1][4] = '*';
    pixelArray[1][5] = '*';
    pixelArray[1][6] = '*';
    pixelArray[1][7] = '*';
    pixelArray[1][8] = '*';
    pixelArray[0][2] = '*';
    pixelArray[0][3] = '*';
    pixelArray[0][4] = '*';
    pixelArray[0][5] = '*';
    pixelArray[0][6] = '*';
    pixelArray[0][7] = '*';
    pixelArray[0][8] = '*';
    pixelArray[0][9] = '*';
}

// Function to display the pixel art
void displayPixelArray(char pixelArray[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (pixelArray[y][x] == '*') {
                printf(COLOR_RED "%c" COLOR_RESET, pixelArray[y][x]);
            } else {
                printf(" "); // Print empty space
            }
        }
        printf("\n");
    }
}

// Main function to execute the pixel art generator
int main() {
    char pixelArray[HEIGHT][WIDTH];
    initializePixelArray(pixelArray);
    drawHeart(pixelArray);
    
    printf("Pixel Art Heart:\n");
    displayPixelArray(pixelArray);
    
    // Pause for a moment so the user can view the art
    sleep(5);
    return 0;
}