//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
    int image[HEIGHT][WIDTH];

    // Initialize image with random values
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image horizontally
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH / 2; ++j) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }

    // Change brightness and contrast
    int brightness = 50;
    int contrast = 25;

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            int value = image[i][j];

            value += brightness;

            if (value < 0) {
                value = 0;
            } else if (value > 255) {
                value = 255;
            }

            value += contrast;

            if (value < 0) {
                value = 0;
            } else if (value > 255) {
                value = 255;
            }

            image[i][j] = value;
        }
    }

    // Print the image
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}