//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
    // Initialize image with random values
    int image[WIDTH][HEIGHT];
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            image[x][y] = rand() % 256;
        }
    }

    // Flip image horizontally
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            int newX = WIDTH - x - 1;
            int newY = y;
            image[newX][newY] = image[x][y];
        }
    }

    // Change brightness and contrast
    int brightness = 50;
    int contrast = 150;
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            int value = image[x][y];
            value = ((value * contrast) / 255) + brightness;
            if (value > 255) {
                value = 255;
            } else if (value < 0) {
                value = 0;
            }
            image[x][y] = value;
        }
    }

    // Print original and modified images
    printf("Original image:\n");
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            printf("%d ", image[x][y]);
        }
        printf("\n");
    }

    printf("\nModified image:\n");
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            printf("%d ", image[x][y]);
        }
        printf("\n");
    }

    return 0;
}