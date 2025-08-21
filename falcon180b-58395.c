//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define HEIGHT 100
#define WIDTH 100

int main() {
    int image[HEIGHT][WIDTH];
    int flipped_image[HEIGHT][WIDTH];
    int brightness_image[HEIGHT][WIDTH];
    int contrast_image[HEIGHT][WIDTH];
    int i, j, k;

    // Initialize the image with some random values
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image horizontally
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            flipped_image[i][j] = image[i][WIDTH-j-1];
        }
    }

    // Change the brightness of the image
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            brightness_image[i][j] = (image[i][j] + 100) % 256;
        }
    }

    // Change the contrast of the image
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            contrast_image[i][j] = ((image[i][j] - 128) * 2) % 256;
        }
    }

    // Print the original image
    printf("Original Image:\n");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Print the flipped image
    printf("\nFlipped Image:\n");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", flipped_image[i][j]);
        }
        printf("\n");
    }

    // Print the brightness adjusted image
    printf("\nBrightness Adjusted Image:\n");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", brightness_image[i][j]);
        }
        printf("\n");
    }

    // Print the contrast adjusted image
    printf("\nContrast Adjusted Image:\n");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", contrast_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}