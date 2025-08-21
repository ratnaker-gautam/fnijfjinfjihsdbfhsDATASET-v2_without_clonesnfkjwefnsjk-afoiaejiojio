//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of pixels in the image
#define PIXELS 100

// Define the possible colors for each pixel
#define RED 1
#define GREEN 2
#define BLUE 3
#define YELLOW 4
#define CYAN 5
#define MAGENTA 6
#define WHITE 7
#define BLACK 8

// Function to generate a random color
int generateRandomColor() {
    int color = rand() % 8;
    return color;
}

// Function to print the pixel art image
void printPixelArt(int image[PIXELS][PIXELS], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }
}

// Function to generate a random pixel art image
void generateRandomImage(int image[PIXELS][PIXELS]) {
    srand(time(NULL));
    for (int i = 0; i < PIXELS; i++) {
        for (int j = 0; j < PIXELS; j++) {
            image[i][j] = generateRandomColor();
        }
    }
}

int main() {
    int image[PIXELS][PIXELS];

    // Generate a random pixel art image
    generateRandomImage(image);

    // Print the pixel art image
    printPixelArt(image, PIXELS, PIXELS);

    return 0;
}