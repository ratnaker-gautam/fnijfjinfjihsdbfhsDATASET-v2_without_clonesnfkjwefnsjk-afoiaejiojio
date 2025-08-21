//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Define a struct to represent a pixel
typedef struct {
    char color; // Either 'G' for green or 'B' for blue
    int x; // Coordinate of the pixel
    int y; // Coordinate of the pixel
} Pixel;

// Define an array to store all the pixels
Pixel pixels[WIDTH][HEIGHT];

// Function to set a pixel to green
void setPixelGreen(int x, int y) {
    pixels[x][y].color = 'G';
}

// Function to set a pixel to blue
void setPixelBlue(int x, int y) {
    pixels[x][y].color = 'B';
}

// Function to print the landscape
void printLandscape() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (pixels[i][j].color == 'G') {
                printf("G");
            } else {
                printf("B");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the pixels with random colors
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            char randomColor = 'G' + (rand() % 2);
            pixels[i][j].color = randomColor;
        }
    }

    // Set some pixels to green and blue
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (i % 2 == 0 && j % 2 == 0) {
                setPixelGreen(i, j);
            } else if (i % 2 == 1 && j % 2 == 1) {
                setPixelBlue(i, j);
            }
        }
    }

    // Print the landscape
    printLandscape();

    return 0;
}