//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
    int image[HEIGHT][WIDTH];
    int flippedImage[HEIGHT][WIDTH];
    int brightness = 50;
    int contrast = 50;

    // Fill the image with random pixels
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            flippedImage[i][j] = image[HEIGHT - i - 1][WIDTH - j - 1];
        }
    }

    // Adjust brightness and contrast
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int newValue = (int) ((double) image[i][j] * (1 + brightness / 100.0) + brightness);
            newValue = (int) ((double) newValue * (1 + contrast / 100.0));
            flippedImage[i][j] = newValue;
        }
    }

    // Print the original image
    printf("Original Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Print the flipped image with adjusted brightness and contrast
    printf("\nFlipped Image with Adjusted Brightness and Contrast:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", flippedImage[i][j]);
        }
        printf("\n");
    }

    return 0;
}