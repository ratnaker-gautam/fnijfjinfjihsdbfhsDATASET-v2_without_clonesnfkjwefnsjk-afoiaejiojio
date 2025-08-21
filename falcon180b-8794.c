//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

int main() {
    int image[HEIGHT][WIDTH];
    int flipped_image[HEIGHT][WIDTH];
    int brightness = 50;
    int contrast = 50;

    // Initialize the image with some random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            flipped_image[HEIGHT - i - 1][WIDTH - j - 1] = image[i][j];
        }
    }

    // Adjust brightness and contrast
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int value = flipped_image[i][j];

            value += brightness;

            if (value > 255) {
                value = 255;
            } else if (value < 0) {
                value = 0;
            }

            value = (value - 128) * contrast / 100 + 128;

            flipped_image[i][j] = value;
        }
    }

    // Print the original and modified images
    printf("Original image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    printf("\nModified image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", flipped_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}