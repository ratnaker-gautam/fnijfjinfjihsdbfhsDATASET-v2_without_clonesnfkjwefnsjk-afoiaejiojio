//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 32
#define HEIGHT 16

// Structure to hold color information
typedef struct {
    unsigned char r, g, b;
} Color;

// Array to hold pixel art data
Color canvas[HEIGHT][WIDTH];

// Function to set a pixel color at (x, y)
void setPixel(int x, int y, Color color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = color;
    }
}

// Function to display the pixel art in the terminal
void displayCanvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Color pixel = canvas[y][x];
            // Set foreground color based on pixel color
            printf("\033[48;2;%d;%d;%dm  ", pixel.r, pixel.g, pixel.b);
        }
        printf("\033[0m\n"); // Reset color
    }
}

// Function to create a simple pattern or image
void createPixelArt() {
    // Set the background to black
    Color black = {0, 0, 0};
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            setPixel(x, y, black);
        }
    }

    // Create a heart shape
    Color red = {255, 0, 0};
    
    // Heart shape coordinates
    int heartPoints[5][4] = {
        {8, 1, 7, 7},
        {7, 2, 8, 8},
        {6, 3, 6, 8},
        {5, 4, 5, 8},
        {4, 5, 4, 8}
    };

    for (int i = 0; i < 5; i++) {
        for (int j = heartPoints[i][0]; j <= heartPoints[i][1]; j++) {
            setPixel(j, heartPoints[i][2], red);
        }
        for (int j = heartPoints[i][2]; j <= heartPoints[i][3]; j++) {
            setPixel(heartPoints[i][0], j, red);
        }
    }

    // Create a simple gradient
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (canvas[y][x].r == 0 && canvas[y][x].g == 0 && canvas[y][x].b == 0) {
                Color gradient;
                gradient.r = (x * 255) / WIDTH;
                gradient.g = (y * 255) / HEIGHT;
                gradient.b = (x + y) % 256;
                setPixel(x, y, gradient);
            }
        }
    }
}

// Main function
int main() {
    createPixelArt();
    
    // Clear the terminal screen
    printf("\033[2J\033[1;1H");

    // Display the pixel art
    displayCanvas();

    // Keep the terminal open
    printf("Press Enter to exit...");
    getchar();

    return 0;
}