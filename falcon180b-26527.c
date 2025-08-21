//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 200
#define WIDTH 200
#define MAX_VALUE 255

int main() {
    int image[HEIGHT][WIDTH];
    int flipped_image[HEIGHT][WIDTH];
    int brightness_image[HEIGHT][WIDTH];
    int contrast_image[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % MAX_VALUE; // initialize image with random values
        }
    }

    // Flip the image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            flipped_image[i][j] = image[HEIGHT - i - 1][j];
        }
    }

    // Increase brightness
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            brightness_image[i][j] = image[i][j] + 50; // increase brightness by 50
        }
    }

    // Increase contrast
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            contrast_image[i][j] = (2 * image[i][j]) - MAX_VALUE; // increase contrast by doubling the value and subtracting from MAX_VALUE
        }
    }

    // Print the images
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

    printf("\nBrightness Increased Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", brightness_image[i][j]);
        }
        printf("\n");
    }

    printf("\nContrast Increased Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", contrast_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}