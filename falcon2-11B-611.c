//Falcon2-11B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to flip an image horizontally
void flipImageHorizontal(int* image, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int temp = image[j];
            image[j] = image[cols - 1 - j];
            image[cols - 1 - j] = temp;
        }
    }
}

// Function to change brightness of an image
void changeBrightness(int* image, int rows, int cols, float brightnessFactor) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int pixelValue = image[j];
            int newPixelValue = round(pixelValue * brightnessFactor);
            image[j] = newPixelValue;
        }
    }
}

// Function to change contrast of an image
void changeContrast(int* image, int rows, int cols, float contrastFactor) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int pixelValue = image[j];
            int newPixelValue = round(pixelValue * contrastFactor);
            image[j] = newPixelValue;
        }
    }
}

int main() {
    // Create a 2D array of size 3x3 with random pixel values
    int image[3][3] = {
        {10, 20, 30},
        {40, 50, 60},
        {70, 80, 90}
    };

    // Flip the image horizontally
    flipImageHorizontal(image, 3, 3);

    // Change the brightness of the image
    changeBrightness(image, 3, 3, 2.0);

    // Change the contrast of the image
    changeContrast(image, 3, 3, 0.5);

    // Print the modified image
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}