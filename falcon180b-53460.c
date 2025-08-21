//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 500
#define HEIGHT 500

// Function to flip the image
void flipImage(int image[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH / 2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH - 1 - j];
            image[i][WIDTH - 1 - j] = temp;
        }
    }
}

// Function to change brightness/contrast
void changeBrightnessContrast(int image[HEIGHT][WIDTH], int brightness, int contrast) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int value = image[i][j] + brightness;
            if (value < 0) {
                value = 0;
            } else if (value > 255) {
                value = 255;
            }
            int newValue = (value * contrast) / 100;
            image[i][j] = newValue;
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH];

    // Initialize the image with random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image
    flipImage(image);

    // Change brightness/contrast
    int brightness = rand() % 256;
    int contrast = rand() % 101;
    changeBrightnessContrast(image, brightness, contrast);

    // Print the image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}