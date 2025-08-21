//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100
#define MAX_VALUE 255

int main(void) {
    int image[HEIGHT][WIDTH];
    int flipped_image[HEIGHT][WIDTH];
    int brightness_adjusted_image[HEIGHT][WIDTH];
    int contrast_adjusted_image[HEIGHT][WIDTH];

    // Initialize the image with random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % MAX_VALUE;
        }
    }

    // Flip the image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            flipped_image[i][j] = image[HEIGHT - 1 - i][WIDTH - 1 - j];
        }
    }

    // Adjust the brightness
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            brightness_adjusted_image[i][j] = image[i][j] * 1.5;
        }
    }

    // Adjust the contrast
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            contrast_adjusted_image[i][j] = (brightness_adjusted_image[i][j] - 127) * 2;
        }
    }

    // Print the original and processed images
    printf("Original Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    printf("\nFlipped Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", flipped_image[i][j]);
        }
        printf("\n");
    }

    printf("\nBrightness Adjusted Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", brightness_adjusted_image[i][j]);
        }
        printf("\n");
    }

    printf("\nContrast Adjusted Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", contrast_adjusted_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}