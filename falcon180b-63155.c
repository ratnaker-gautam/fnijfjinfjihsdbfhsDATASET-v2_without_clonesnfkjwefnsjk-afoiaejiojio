//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

int main() {
    int image[WIDTH][HEIGHT];
    int flippedImage[WIDTH][HEIGHT];
    int brightness = 0;
    int contrast = 0;
    int i, j;

    // initialize image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // flip image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            flippedImage[HEIGHT - j - 1][i] = image[i][j];
        }
    }

    // change brightness
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            flippedImage[i][j] += brightness;
        }
    }

    // change contrast
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            flippedImage[i][j] = (flippedImage[i][j] - 128) * contrast + 128;
        }
    }

    // print image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", flippedImage[i][j]);
        }
        printf("\n");
    }

    return 0;
}