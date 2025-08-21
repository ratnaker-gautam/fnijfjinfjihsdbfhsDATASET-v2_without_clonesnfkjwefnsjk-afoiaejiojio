//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

int main(void) {
    int image[WIDTH][HEIGHT];
    int flipped_image[WIDTH][HEIGHT];
    int brightness = 50;
    int contrast = 50;

    // Initialize image with random values
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            flipped_image[i][j] = image[WIDTH - i - 1][HEIGHT - j - 1];
        }
    }

    // Adjust brightness and contrast
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int value = flipped_image[i][j] + brightness;
            value = (value * (100 + contrast)) / 100;
            if (value > 255) {
                value = 255;
            } else if (value < 0) {
                value = 0;
            }
            flipped_image[i][j] = value;
        }
    }

    // Print the original and modified images
    printf("Original image:\n");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    printf("\nModified image:\n");
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", flipped_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}