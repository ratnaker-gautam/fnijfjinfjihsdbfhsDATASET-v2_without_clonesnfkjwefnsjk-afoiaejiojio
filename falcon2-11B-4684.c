//Falcon2-11B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to flip an image horizontally
void flip_image(int *image, int rows, int cols) {
    int temp;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            temp = image[i * cols + j];
            image[i * cols + j] = image[(cols - 1 - j) * rows + i];
            image[(cols - 1 - j) * rows + i] = temp;
        }
    }
}

// Function to change image brightness/contrast
void adjust_brightness(int *image, int rows, int cols, float factor) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int brightness = image[i * cols + j];
            image[i * cols + j] = brightness * factor;
        }
    }
}

// Function to apply both operations to an image
void process_image(int *image, int rows, int cols) {
    flip_image(image, rows, cols);
    adjust_brightness(image, rows, cols, 1.5);
}

int main() {
    // Create an image array with random values
    int image[100][100];

    // Fill the image array with random values
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            image[i][j] = rand() % 255;
        }
    }

    // Print the original image
    printf("Original Image:\n");
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf("%2d", image[i][j]);
        }
        printf("\n");
    }

    // Process the image
    process_image(image, 100, 100);

    // Print the processed image
    printf("Processed Image:\n");
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf("%2d", image[i][j]);
        }
        printf("\n");
    }

    return 0;
}