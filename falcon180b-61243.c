//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 256
#define HEIGHT 256

// Function to flip an image horizontally
void flip_horizontally(int image[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH/2; j++) {
            int temp = image[j][i];
            image[j][i] = image[WIDTH-1-j][i];
            image[WIDTH-1-j][i] = temp;
        }
    }
}

// Function to change the brightness of an image
void change_brightness(int image[WIDTH][HEIGHT], int factor) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int pixel = image[j][i];
            int new_pixel = (int)round((pixel + factor*255) / (1 + factor));
            image[j][i] = new_pixel;
        }
    }
}

// Function to change the contrast of an image
void change_contrast(int image[WIDTH][HEIGHT], int factor) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int pixel = image[j][i];
            int new_pixel = (int)round((pixel - 128) * factor + 128);
            image[j][i] = new_pixel;
        }
    }
}

int main() {
    int image[WIDTH][HEIGHT];

    // Initialize the image with some random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[j][i] = rand() % 256;
        }
    }

    // Flip the image horizontally
    flip_horizontally(image);

    // Change the brightness of the image
    change_brightness(image, 1.5);

    // Change the contrast of the image
    change_contrast(image, 2);

    // Print the modified image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[j][i]);
        }
        printf("\n");
    }

    return 0;
}