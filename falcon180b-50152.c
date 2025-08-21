//Falcon-180B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define HEIGHT 100
#define WIDTH 100
#define MAX_VALUE 255

// Function to flip the image horizontally
void flipHorizontally(int image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH / 2; j++) {
            // Swap the left and right halves of each row
            int temp = image[i][j];
            image[i][j] = image[i][WIDTH - j - 1];
            image[i][WIDTH - j - 1] = temp;
        }
    }
}

// Function to change the brightness of the image
void changeBrightness(int image[HEIGHT][WIDTH], int delta) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Calculate the new pixel value based on the current value and the delta
            int newValue = image[i][j] + delta;
            // Clamp the new value to the range 0-255
            if (newValue < 0) {
                newValue = 0;
            } else if (newValue > MAX_VALUE) {
                newValue = MAX_VALUE;
            }
            // Update the pixel value in the image
            image[i][j] = newValue;
        }
    }
}

// Function to change the contrast of the image
void changeContrast(int image[HEIGHT][WIDTH], int factor) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Calculate the new pixel value based on the current value and the factor
            int newValue = (image[i][j] * factor) / 100;
            // Clamp the new value to the range 0-255
            if (newValue < 0) {
                newValue = 0;
            } else if (newValue > MAX_VALUE) {
                newValue = MAX_VALUE;
            }
            // Update the pixel value in the image
            image[i][j] = newValue;
        }
    }
}

int main() {
    // Initialize the image with random values
    int image[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = rand() % MAX_VALUE;
        }
    }

    // Flip the image horizontally
    flipHorizontally(image);

    // Change the brightness of the image by 50
    changeBrightness(image, 50);

    // Change the contrast of the image by 150%
    changeContrast(image, 150);

    // Print the modified image
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}