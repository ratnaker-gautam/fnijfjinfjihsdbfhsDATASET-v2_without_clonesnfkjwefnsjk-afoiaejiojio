//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
    int image[WIDTH][HEIGHT];
    int flipped_image[HEIGHT][WIDTH];
    int brightness;
    int contrast;

    // Fill the image with random values
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            flipped_image[j][i] = image[i][j];
        }
    }

    // Adjust brightness and contrast
    brightness = 50; // Increase brightness by 50%
    contrast = 1.5; // Increase contrast by 50%

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int value = flipped_image[j][i];

            value = round((value * contrast) + brightness);

            if (value > 255) {
                value = 255;
            } else if (value < 0) {
                value = 0;
            }

            flipped_image[j][i] = value;
        }
    }

    // Display the original and flipped images
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", flipped_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}