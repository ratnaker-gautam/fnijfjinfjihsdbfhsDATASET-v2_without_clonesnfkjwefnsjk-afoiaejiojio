//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
    int image[HEIGHT][WIDTH];
    int flipped_image[HEIGHT][WIDTH];
    int brightness_image[HEIGHT][WIDTH];
    int contrast_image[HEIGHT][WIDTH];

    // Fill the image with some random values
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            image[y][x] = rand() % 256;
        }
    }

    // Flip the image horizontally
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            flipped_image[y][x] = image[y][WIDTH - x - 1];
        }
    }

    // Adjust the brightness and contrast
    double brightness = 1.5;
    double contrast = 2;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            brightness_image[y][x] = (int) (image[y][x] * brightness);
            contrast_image[y][x] = (int) ((brightness_image[y][x] - 128) * contrast + 128);
        }
    }

    // Print the original and processed images
    printf("Original image:\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", image[y][x]);
        }
        printf("\n");
    }

    printf("\nFlipped image:\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", flipped_image[y][x]);
        }
        printf("\n");
    }

    printf("\nBrightness and contrast adjusted image:\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", contrast_image[y][x]);
        }
        printf("\n");
    }

    return 0;
}