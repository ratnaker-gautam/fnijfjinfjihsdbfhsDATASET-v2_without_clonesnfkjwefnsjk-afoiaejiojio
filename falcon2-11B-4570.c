//Falcon2-11B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to flip an image horizontally
void flip_horizontal(int *image, int height, int width) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width / 2; j++) {
            int temp = image[i * width + j];
            image[i * width + j] = image[i * width + width - 1 - j];
            image[i * width + width - 1 - j] = temp;
        }
    }
}

// Function to change the brightness of an image
void change_brightness(int *image, int height, int width, int factor) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            image[i * width + j] = (image[i * width + j] * factor);
        }
    }
}

// Function to change the contrast of an image
void change_contrast(int *image, int height, int width, int factor) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            image[i * width + j] = (image[i * width + j] * factor) + 255;
        }
    }
}

int main() {
    int height = 5, width = 10;
    int image[height * width];

    // Initializing image
    for (int i = 0; i < height * width; i++) {
        image[i] = i % 256;
    }

    printf("Original image:\n");
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%3d", image[i * width + j]);
        }
        printf("\n");
    }

    // Flipping the image horizontally
    flip_horizontal(image, height, width);

    printf("\nFlipped image:\n");
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%3d", image[i * width + j]);
        }
        printf("\n");
    }

    // Changing the brightness of the image
    int factor = 2;
    change_brightness(image, height, width, factor);

    printf("\nBrightness factor: %d\nBrightened image:\n", factor);
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%3d", image[i * width + j]);
        }
        printf("\n");
    }

    // Changing the contrast of the image
    factor = 1.5;
    change_contrast(image, height, width, factor);

    printf("\nContrast factor: %d\nContrasted image:\n", factor);
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%3d", image[i * width + j]);
        }
        printf("\n");
    }

    return 0;
}