//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 200
#define HEIGHT 200

int main() {
    // Define the image pixels
    int image[WIDTH][HEIGHT];

    // Initialize the image with random values
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Display the original image
    printf("Original Image:\n");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Flip the image horizontally
    int flippedImage[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            flippedImage[i][j] = image[WIDTH - i - 1][j];
        }
    }

    // Display the flipped image
    printf("\nFlipped Image:\n");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", flippedImage[i][j]);
        }
        printf("\n");
    }

    // Change the brightness of the image
    int brightImage[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            brightImage[i][j] = image[i][j] + 50;
        }
    }

    // Display the bright image
    printf("\nBright Image:\n");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", brightImage[i][j]);
        }
        printf("\n");
    }

    // Change the contrast of the image
    int contrastImage[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            contrastImage[i][j] = image[i][j] * 2;
        }
    }

    // Display the contrast image
    printf("\nContrast Image:\n");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", contrastImage[i][j]);
        }
        printf("\n");
    }

    return 0;
}