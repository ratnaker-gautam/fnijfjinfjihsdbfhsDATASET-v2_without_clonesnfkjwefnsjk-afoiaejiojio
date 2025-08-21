//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 200
#define WIDTH 200

int main() {
    int image[HEIGHT][WIDTH];
    int new_image[HEIGHT][WIDTH];
    int i, j;

    // Initialize image with some values
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            image[i][j] = i * WIDTH + j;
        }
    }

    // Flip the image
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            new_image[i][j] = image[HEIGHT - i - 1][j];
        }
    }

    // Change brightness
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            new_image[i][j] += 50;
        }
    }

    // Change contrast
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            new_image[i][j] = (new_image[i][j] * 2) - 255;
        }
    }

    // Print original and modified images
    printf("Original Image:\n");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    printf("\nModified Image:\n");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", new_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}