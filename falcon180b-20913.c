//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
    int image[WIDTH][HEIGHT]; // declare the 2D array to hold the image data
    int flipped_image[WIDTH][HEIGHT]; // declare the 2D array to hold the flipped image data
    int i, j;

    // initialize the image with some random values
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // flip the image horizontally
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            flipped_image[i][j] = image[WIDTH - i - 1][j];
        }
    }

    // change the brightness of the flipped image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            flipped_image[i][j] += 50; // increase the brightness by 50
        }
    }

    // change the contrast of the flipped image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            flipped_image[i][j] = (flipped_image[i][j] * 2) / 3; // increase the contrast by 2/3
        }
    }

    // print the original image
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    // print the flipped image with increased brightness and contrast
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", flipped_image[i][j]);
        }
        printf("\n");
    }

    return 0;
}