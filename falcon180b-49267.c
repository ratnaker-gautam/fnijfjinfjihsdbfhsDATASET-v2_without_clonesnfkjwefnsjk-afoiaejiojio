//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

#define BLACK 0
#define WHITE 255

int main() {
    int image[WIDTH][HEIGHT];
    int flipped_image[WIDTH][HEIGHT];
    int bright_image[WIDTH][HEIGHT];
    int contrast_image[WIDTH][HEIGHT];
    int i, j;

    // Initialize the image with random values
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            flipped_image[i][HEIGHT - 1 - j] = image[i][j];
        }
    }

    // Adjust brightness
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            bright_image[i][j] = (int) (image[i][j] * 1.5);
        }
    }

    // Adjust contrast
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            contrast_image[i][j] = (int) ((image[i][j] - 127) * 2);
        }
    }

    // Print the original image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // Print the flipped image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", flipped_image[i][j]);
        }
        printf("\n");
    }

    // Print the bright image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", bright_image[i][j]);
        }
        printf("\n");
    }

    // Print the contrast image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", contrast_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}