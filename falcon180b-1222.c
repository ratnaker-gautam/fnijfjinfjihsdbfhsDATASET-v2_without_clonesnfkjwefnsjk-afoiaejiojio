//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define IMAGE_WIDTH 100
#define IMAGE_HEIGHT 100

int main() {
    int image[IMAGE_WIDTH][IMAGE_HEIGHT];
    int flipped_image[IMAGE_WIDTH][IMAGE_HEIGHT];
    int brightness_image[IMAGE_WIDTH][IMAGE_HEIGHT];
    int contrast_image[IMAGE_WIDTH][IMAGE_HEIGHT];

    // Initialize the image with random values
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            flipped_image[i][j] = image[IMAGE_WIDTH - i - 1][j];
        }
    }

    // Adjust brightness
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            int value = image[i][j];
            value += (rand() % 50) - 25;
            if (value < 0) {
                value = 0;
            } else if (value > 255) {
                value = 255;
            }
            brightness_image[i][j] = value;
        }
    }

    // Adjust contrast
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            int value = image[i][j];
            value = (int) (value * (1.0 + rand() % 100) / 100);
            if (value < 0) {
                value = 0;
            } else if (value > 255) {
                value = 255;
            }
            contrast_image[i][j] = value;
        }
    }

    // Display the original image
    printf("Original Image:\n");
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            printf("%3d ", image[i][j]);
        }
        printf("\n");
    }

    // Display the flipped image
    printf("\nFlipped Image:\n");
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            printf("%3d ", flipped_image[i][j]);
        }
        printf("\n");
    }

    // Display the brightness-adjusted image
    printf("\nBrightness-Adjusted Image:\n");
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            printf("%3d ", brightness_image[i][j]);
        }
        printf("\n");
    }

    // Display the contrast-adjusted image
    printf("\nContrast-Adjusted Image:\n");
    for (int i = 0; i < IMAGE_WIDTH; i++) {
        for (int j = 0; j < IMAGE_HEIGHT; j++) {
            printf("%3d ", contrast_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}