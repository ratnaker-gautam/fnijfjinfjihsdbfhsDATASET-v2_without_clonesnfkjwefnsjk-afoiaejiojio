//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 200
#define HEIGHT 100

// function to flip an image
void flipImage(int image[HEIGHT][WIDTH], int flippedImage[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            flippedImage[i][j] = image[i][WIDTH - j - 1];
        }
    }
}

// function to change brightness and contrast
void changeBrightnessContrast(int image[HEIGHT][WIDTH], int newImage[HEIGHT][WIDTH], int brightness, int contrast) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = (int) (image[i][j] * contrast + brightness);
            newImage[i][j] = value > 255? 255 : value < 0? 0 : value;
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH], flippedImage[HEIGHT][WIDTH], newImage[HEIGHT][WIDTH];

    // initialize the image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = i * WIDTH + j;
        }
    }

    // flip the image
    flipImage(image, flippedImage);

    // change brightness and contrast
    int brightness = 50;
    int contrast = 2;
    changeBrightnessContrast(flippedImage, newImage, brightness, contrast);

    // print the new image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", newImage[i][j]);
        }
        printf("\n");
    }

    return 0;
}