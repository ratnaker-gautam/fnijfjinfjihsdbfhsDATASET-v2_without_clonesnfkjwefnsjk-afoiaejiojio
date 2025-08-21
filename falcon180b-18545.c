//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100

// Function to flip the image
void flipImage(int image[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH / 2; j++) {
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }
}

// Function to adjust brightness
void adjustBrightness(int image[HEIGHT][WIDTH], int factor) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int pixel = image[i][j];
            int newPixel = pixel + factor;
            if (newPixel > 255) {
                newPixel = 255;
            } else if (newPixel < 0) {
                newPixel = 0;
            }
            image[i][j] = newPixel;
        }
    }
}

// Function to adjust contrast
void adjustContrast(int image[HEIGHT][WIDTH], int factor) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int pixel = image[i][j];
            int newPixel = pixel * factor;
            if (newPixel > 255) {
                newPixel = 255;
            } else if (newPixel < 0) {
                newPixel = 0;
            }
            image[i][j] = newPixel;
        }
    }
}

int main() {
    int image[HEIGHT][WIDTH];

    // Initialize the image with some values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % 256;
        }
    }

    // Flip the image
    flipImage(image);

    // Adjust brightness
    adjustBrightness(image, 50);

    // Adjust contrast
    adjustContrast(image, 2);

    // Print the final image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}