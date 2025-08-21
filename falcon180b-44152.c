//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
    int i, j;
    float image[WIDTH][HEIGHT];

    // Initialize image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            image[i][j] = (float)i / WIDTH;
        }
    }

    // Flip image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT / 2; j++) {
            float temp = image[i][j];
            image[i][j] = image[i][HEIGHT - j - 1];
            image[i][HEIGHT - j - 1] = temp;
        }
    }

    // Change brightness
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            image[i][j] += 0.5; // Increase brightness by 50%
        }
    }

    // Change contrast
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            image[i][j] *= 2; // Double the contrast
        }
    }

    // Print image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%f ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}