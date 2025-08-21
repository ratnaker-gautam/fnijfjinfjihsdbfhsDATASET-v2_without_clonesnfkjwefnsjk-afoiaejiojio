//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
    int image[HEIGHT][WIDTH];
    int flippedImage[HEIGHT][WIDTH];
    int brightness = 0;
    int contrast = 0;

    // Initialize the image with some random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image horizontally
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            flippedImage[i][j] = image[i][WIDTH - j - 1];
        }
    }

    // Adjust the brightness and contrast
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int value = flippedImage[i][j];
            value += brightness;
            value = (value * contrast) / 256;
            flippedImage[i][j] = value;
        }
    }

    // Print the original and flipped images
    printf("Original image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    printf("\nFlipped image with adjusted brightness and contrast:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", flippedImage[i][j]);
        }
        printf("\n");
    }

    return 0;
}