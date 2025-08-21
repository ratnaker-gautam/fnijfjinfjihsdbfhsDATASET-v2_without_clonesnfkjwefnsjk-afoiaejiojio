//Falcon2-11B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to flip an image horizontally
void flipImage(int *image, int width, int height) {
    int temp;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            temp = image[i * width + j];
            image[i * width + j] = image[(height - 1 - i) * width + j];
            image[(height - 1 - i) * width + j] = temp;
        }
    }
}

// Function to change brightness of an image
void changeBrightness(int *image, int width, int height, double factor) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int pixelValue = image[i * width + j];
            int newPixelValue = pixelValue * (factor + 1);
            if (newPixelValue > 255) newPixelValue = 255;
            if (newPixelValue < 0) newPixelValue = 0;
            image[i * width + j] = newPixelValue;
        }
    }
}

// Function to change contrast of an image
void changeContrast(int *image, int width, int height, double factor) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int pixelValue = image[i * width + j];
            int newPixelValue = pixelValue * (factor + 1);
            if (newPixelValue > 255) newPixelValue = 255;
            if (newPixelValue < 0) newPixelValue = 0;
            image[i * width + j] = newPixelValue;
        }
    }
}

int main() {
    int image[100][100] = {
        /*... original image data... */
    };

    int newImage[100][100] = {
        /*... original image data... */
    };

    int width = 100;
    int height = 100;

    // Flip the image horizontally
    flipImage(image, width, height);

    // Change the brightness of the image
    double brightnessFactor = 1.5;
    changeBrightness(image, width, height, brightnessFactor);

    // Change the contrast of the image
    double contrastFactor = 0.8;
    changeContrast(image, width, height, contrastFactor);

    // Display the modified image
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%d ", newImage[i][j]);
        }
        printf("\n");
    }

    return 0;
}