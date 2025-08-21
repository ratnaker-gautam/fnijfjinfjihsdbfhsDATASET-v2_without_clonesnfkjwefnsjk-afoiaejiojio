//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

// Function to flip an image horizontally
void flip_horizontal(int image[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH/2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH-1-j];
            image[i][WIDTH-1-j] = temp;
        }
    }
}

// Function to adjust brightness and contrast
void adjust_brightness_contrast(int image[HEIGHT][WIDTH], float brightness, float contrast) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = image[i][j];
            int new_value = (int) (brightness * value + 50) + contrast * (value - 128);
            if (new_value < 0) {
                new_value = 0;
            } else if (new_value > 255) {
                new_value = 255;
            }
            image[i][j] = new_value;
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH];

    // Initialize the image with some random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image horizontally
    flip_horizontal(image);

    // Adjust brightness and contrast
    adjust_brightness_contrast(image, 1.5, 1.2);

    // Print the image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}